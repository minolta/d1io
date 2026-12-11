#ifndef CHECKCONNECTION_H
#define CHECKCONNECTION_H

#include <Arduino.h>
#include "Configfile.h"
#include <ESP8266HTTPClient.h>
#include <ESP8266WiFi.h>

#define WIFI_MAX_NETS 5

void wifiLoadNetworks(Configfile *p);
bool wifiConnectBlocking(Configfile *p, int maxAttempts);
int talktoServer(String ip, String name, long uptime, Configfile *p);
bool pingHostAddr(const String &hostOrIp, Configfile *p);
bool pingHostTarget(Configfile *p);
String pingHostJson(Configfile *p);
void reconnectWifi(Configfile *p);
bool checkConnection(Configfile *p, const String &ip, const String &name, long uptime);

#endif
