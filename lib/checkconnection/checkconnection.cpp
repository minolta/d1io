#include "checkconnection.h"
#include <ESP8266Ping.h>
#include <ESP8266WiFiMulti.h>

static const int HTTP_TIMEOUT_MS = 5000;
static ESP8266WiFiMulti WiFiMulti;
static int wifiNetCount = 0;

static const char *WIFI_SSID_KEYS[WIFI_MAX_NETS] = {
    "ssid", "ssid1", "ssid2", "ssid3", "ssid4"};
static const char *WIFI_PASS_KEYS[WIFI_MAX_NETS] = {
    "password", "password1", "password2", "password3", "password4"};

void wifiLoadNetworks(Configfile *p)
{
  WiFiMulti.cleanAPlist();
  wifiNetCount = 0;
  for (int i = 0; i < WIFI_MAX_NETS; i++)
  {
    const String ssid = p->getConfig(WIFI_SSID_KEYS[i], "");
    if (ssid.length() == 0)
      continue;
    const String pass = p->getConfig(WIFI_PASS_KEYS[i], "");
    if (WiFiMulti.addAP(ssid.c_str(), pass.c_str()))
    {
      wifiNetCount++;
      Serial.print(F("WiFi list #"));
      Serial.print(i);
      Serial.print(F(": "));
      Serial.println(ssid);
    }
  }
}

bool wifiConnectBlocking(Configfile *p, int maxAttempts)
{
  wifiLoadNetworks(p);
  if (wifiNetCount == 0)
  {
    Serial.println(F("No WiFi networks in config"));
    return false;
  }

  WiFi.mode(WIFI_STA);
  Serial.println(F("Connect multi SSID"));
  int ft = 0;
  while (WiFiMulti.run() != WL_CONNECTED)
  {
    delay(250);
    ft++;
    if (ft > maxAttempts)
    {
      Serial.println(F("Multi SSID connect timeout"));
      return false;
    }
    Serial.print(F("."));
  }
  Serial.println();
  Serial.println(WiFi.localIP());
  Serial.print(F("Connected to: "));
  Serial.println(WiFi.SSID());
  return true;
}

static String pingHostFromConfig(Configfile *p)
{
  return p->getConfig("pinghost", "");
}

static int pingPortFromConfig(Configfile *p)
{
  return p->getIntConfig("pingport", 888);
}

static bool resolveHost(const String &hostOrIp, IPAddress &addr)
{
  if (addr.fromString(hostOrIp))
    return true;
  return WiFi.hostByName(hostOrIp.c_str(), addr);
}

static bool pingHostTcp(const IPAddress &addr, uint16_t port)
{
  WiFiClient client;
  Serial.print(F("TCP check "));
  Serial.print(addr);
  Serial.print(':');
  Serial.println(port);
  const bool ok = client.connect(addr, port);
  if (ok)
    client.stop();
  return ok;
}

bool pingHostAddr(const String &hostOrIp, Configfile *p)
{
  if (hostOrIp.length() == 0 || p == nullptr)
    return false;

  IPAddress addr;
  if (!resolveHost(hostOrIp, addr))
  {
    Serial.println(F("DNS resolve failed"));
    return false;
  }

  Serial.print(F("ICMP ping "));
  Serial.println(addr);
  if (Ping.ping(addr, 3))
  {
    Serial.print(F("ICMP ok ms="));
    Serial.println(Ping.averageTime());
    return true;
  }
  Serial.println(F("ICMP fail, try TCP"));

  const uint16_t port = (uint16_t)pingPortFromConfig(p);
  return pingHostTcp(addr, port);
}

bool pingHostTarget(Configfile *p)
{
  const String host = pingHostFromConfig(p);
  if (host.length() == 0)
  {
    Serial.println(F("pinghost not set in config"));
    return false;
  }

  Serial.print(F("Ping host "));
  Serial.println(host);
  return pingHostAddr(host, p);
}

String pingHostJson(Configfile *p)
{
  const String host = pingHostFromConfig(p);
  char buf[160];
  if (host.length() == 0)
    return String(F("{\"pinghost\":\"\",\"ok\":0,\"error\":\"no pinghost in config\"}"));

  Serial.print(F("Ping host "));
  Serial.println(host);

  IPAddress addr;
  if (!resolveHost(host, addr))
    return String(F("{\"pinghost\":\"")) + host + F("\",\"ok\":0,\"error\":\"dns\"}");

  if (Ping.ping(addr, 3))
  {
    snprintf(buf, sizeof(buf), "{\"pinghost\":\"%s\",\"ok\":1,\"method\":\"icmp\",\"ms\":%u}",
             host.c_str(), Ping.averageTime());
    return String(buf);
  }

  const uint16_t port = (uint16_t)pingPortFromConfig(p);
  if (pingHostTcp(addr, port))
  {
    snprintf(buf, sizeof(buf), "{\"pinghost\":\"%s\",\"ok\":1,\"method\":\"tcp\",\"port\":%u}",
             host.c_str(), port);
    return String(buf);
  }

  snprintf(buf, sizeof(buf), "{\"pinghost\":\"%s\",\"ok\":0,\"port\":%u}", host.c_str(), port);
  return String(buf);
}

void reconnectWifi(Configfile *p)
{
  Serial.println(F("Reconnect WiFi (multi SSID)"));
  WiFi.disconnect();
  delay(500);
  wifiLoadNetworks(p);
  for (int i = 0; i < 40; i++)
  {
    if (WiFiMulti.run() == WL_CONNECTED)
    {
      Serial.print(F("Reconnected to: "));
      Serial.println(WiFi.SSID());
      return;
    }
    delay(250);
  }
  Serial.println(F("Reconnect failed"));
}

int talktoServer(String ip, String name, long uptime, Configfile *p)
{
  const String base = p->getConfig("talkurl", "http://192.168.88.21:3334/hello");
  const String talkurl = base + "/" + ip + "/" + String(uptime) + "/" + name;
  WiFiClient client;
  HTTPClient http;

  Serial.print(F("Check server "));
  Serial.println(talkurl);
  http.setTimeout(HTTP_TIMEOUT_MS);
  http.begin(client, talkurl);
  const int httpResponseCode = http.GET();
  Serial.print(F("HTTP "));
  Serial.println(httpResponseCode);
  if (httpResponseCode > 0)
    Serial.println(http.getString());
  http.end();
  return httpResponseCode;
}

bool checkConnection(Configfile *p, const String &ip, const String &name, long uptime)
{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println(F("WiFi not connected"));
    reconnectWifi(p);
    return false;
  }

  if (pingHostTarget(p))
  {
    Serial.println(F("Pinghost OK"));
    return true;
  }
  Serial.println(F("Pinghost failed"));

  const int code = talktoServer(ip, name, uptime, p);
  if (code == 200)
  {
    Serial.println(F("Server OK"));
    return true;
  }

  Serial.println(F("Connection check failed, reconnect WiFi"));
  reconnectWifi(p);
  return false;
}
