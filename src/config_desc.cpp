#include "config_desc.h"
#include <string.h>

struct ConfigDescItem
{
    const char *key;
    const char *desc;
};

static const ConfigDescItem CONFIG_DESC[] = {
    {"ssid", "WiFi network #0 (primary)"},
    {"password", "WiFi password #0"},
    {"ssid1", "WiFi network #1 (optional)"},
    {"password1", "WiFi password #1"},
    {"ssid2", "WiFi network #2 (optional)"},
    {"password2", "WiFi password #2"},
    {"ssid3", "WiFi network #3 (optional)"},
    {"password3", "WiFi password #3"},
    {"ssid4", "WiFi network #4 (optional)"},
    {"password4", "WiFi password #4"},
    {"wifitimeout", "Seconds before WiFi reconnect (default 60)"},
    {"maxconnecttimeout", "Max WiFi connect attempts (default 60)"},
    {"havetorestart", "1 = restart if WiFi fails repeatedly"},
    {"apmoderun", "AP mode run time minutes"},
    {"logslots", "In-memory log ring size 4-48 (default 16)"},
    {"checkinurl", "Server URL for check-in POST"},
    {"checkintime", "Check-in interval seconds (default 600)"},
    {"checkconnectiontime", "Connection health check interval seconds (default 600)"},
    {"talkurl", "Hello server base URL (fallback if pinghost fails)"},
    {"pinghost", "IP or hostname to ping for connection check and /ping"},
    {"pingport", "TCP port if ICMP ping blocked (default 888)"},
    {"otaurl", "Firmware OTA update URL base"},
    {"otahost", "OTA host name"},
    {"otatime", "OTA check interval seconds (default 600)"},
    {"updatetimestampurl", "URL to sync device timestamp"},
    {"timezone", "Timezone offset seconds (default 25000)"},
    {"D5mode", "D5 pin mode: 0=INPUT 1=OUTPUT"},
    {"D5initvalue", "D5 initial output: 0=LOW 1=HIGH"},
    {"D6mode", "D6 pin mode: 0=INPUT 1=OUTPUT"},
    {"D6initvalue", "D6 initial output: 0=LOW 1=HIGH"},
    {"D7mode", "D7 pin mode: 0=INPUT 1=OUTPUT"},
    {"D7initvalue", "D7 initial output: 0=LOW 1=HIGH"},
    {"D8mode", "D8 pin mode: 0=INPUT 1=OUTPUT"},
    {"D8initvalue", "D8 initial output: 0=LOW 1=HIGH"},
    {"havedht", "1 = enable DHT temp/humidity sensor"},
    {"havesht", "1 = enable SHT temp/humidity sensor"},
    {"haveds", "1 = enable DS18B20 temperature sensor"},
    {"havea0", "1 = enable analog A0"},
    {"havesoisensor", "1 = enable soil moisture on A0"},
    {"va0", "A0 voltage offset"},
    {"sensorvalue", "Sensor scale factor"},
    {"senservalue", "Sensor scale factor (legacy key name)"},
    {"readdhttime", "DHT read interval seconds"},
    {"ntpupdatetime", "NTP sync interval seconds"},
    {"restarttime", "Auto-restart interval seconds"},
    {"readnextsoi", "Soil read interval milliseconds"},
    {"airvalue", "A0 raw value in dry air (/findair)"},
    {"wetvalue", "A0 raw value in water (/findwet)"},
};

static const char DESC_DEFAULT[] = "Custom config key";

const char *configDescFor(const char *key)
{
    if (key == nullptr)
        return DESC_DEFAULT;
    const size_t n = sizeof(CONFIG_DESC) / sizeof(CONFIG_DESC[0]);
    for (size_t i = 0; i < n; i++)
    {
        if (strcmp(CONFIG_DESC[i].key, key) == 0)
            return CONFIG_DESC[i].desc;
    }
    return DESC_DEFAULT;
}

String configRowHtml(const String &k, const String &v)
{
    String res;
    res.reserve(k.length() * 4 + v.length() * 2 + 250);
    res += "<tr><td>";
    res += k;
    res += "</td><td class=\"desc\">";
    res += configDescFor(k.c_str());
    res += "</td><td><label class=\"val\" id=";
    res += k;
    res += "value>";
    res += v;
    res += "</label></td><td><input id=";
    res += k;
    res += " type=\"text\" value=\"";
    res += v;
    res += "\"></td><td><button class=\"btn btn-set\" type=\"button\" onClick=\"setvalue(this,'";
    res += k;
    res += "','";
    res += v;
    res += "')\">Save</button></td><td><button class=\"btn btn-rm\" type=\"button\" onClick=\"remove('";
    res += k;
    res += "')\">Del</button></td></tr>";
    return res;
}
