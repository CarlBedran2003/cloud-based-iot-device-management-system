

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Preferences.h>
#include <WebServer.h>
#include <time.h>


// const char* ssid = "Bedran2";
// const char* password = "180102AeB";


unsigned long lastPublish = 0;
unsigned long publishInterval = 5000;
unsigned long lastClockPrint = 0;


WiFiClientSecure secureClient;
PubSubClient mqttClient(secureClient);


const char* mqtt_server = "b587b02bcf1d4e0fbede90319336710f.s1.eu.hivemq.cloud";
const int mqtt_port = 8883;

const char* mqtt_username = "esp32";
const char* mqtt_password = "carlbedran";




const int LED_PIN = 16;
#define DHTPIN 21
#define BUTTON_PIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
Preferences preferences;

WebServer server(80);



const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 2 * 3600;      // Lebanon UTC+2 
const int daylightOffset_sec = 3600;      // DST = +1 hour

String alarmList = "";
const int MAX_ALARMS = 10;

String alarms[MAX_ALARMS];

int alarmCount = 0;

unsigned long lastAlarmCheck = 0;
String lastTriggeredAlarm = "";
int schedulerMode = 1;





const char* root_ca = R"EOF(
-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw
TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh
cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4
WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu
ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY
MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc
h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+
0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U
A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW
T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH
B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC
B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv
KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn
OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn
jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw
qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI
rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV
HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq
hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ
3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK
NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5
ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur
TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC
jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc
oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq
4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA
mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d
emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----
)EOF";


void connectMQTT() {
  Serial.println("Connecting to MQTT...");

    if (mqttClient.connect("ESP32_Client", mqtt_username, mqtt_password)) {

        Serial.println("MQTT Connected!");

        mqttClient.subscribe("home/led");
        Serial.println("Subscribed to: home/led");

        mqttClient.subscribe("home/settings/interval");
        Serial.println("Subscribed to: home/settings/interval");

        mqttClient.subscribe("home/settings/alarms");
        Serial.println("Subscribed to: home/settings/alarms");

        mqttClient.subscribe("home/settings/mode");
        Serial.println("Subscribed to: home/settings/mode");

    }
}

void callback(char* topic, byte* payload, unsigned int length)
{
    String message = "";

    for (int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }

    Serial.print("Topic: ");
    Serial.println(topic);

    Serial.print("Message: ");
    Serial.println(message);

    // LED Control
    if (String(topic) == "home/led")
    {
        if (message == "ON")
        {
            digitalWrite(LED_PIN, HIGH);
            Serial.println("LED ON");
        }
        else if (message == "OFF")
        {
            digitalWrite(LED_PIN, LOW);
            Serial.println("LED OFF");
        }
    }

// Publish Interval
else if (String(topic) == "home/settings/interval")
{
    int interval = message.toInt();

    if (interval > 0)
    {
        publishInterval = interval * 1000;

        preferences.putULong("interval", publishInterval);

        Serial.print("New publish interval: ");
        Serial.print(interval);
        Serial.println(" seconds");

        Serial.println("Interval saved to flash memory");
    }
    }

    // Alarm List
    else if (String(topic) == "home/settings/alarms")
    {
        alarmList = message;

        preferences.putString("alarms", alarmList);
        parseAlarms();

        Serial.println("Alarm list received:");
        Serial.println(alarmList);

        Serial.println("Alarm list saved to flash memory.");
    }

    else if (String(topic) == "home/settings/mode")
{
    schedulerMode = message.toInt();

    preferences.putInt("mode", schedulerMode);

    Serial.print("Scheduler mode received: ");
    Serial.println(schedulerMode);

    Serial.println("Scheduler mode saved to flash memory.");
}

}


void startConfigurationPortal()
{
    Serial.println("Starting Access Point...");

    // Put the ESP32 into Access Point mode
    WiFi.mode(WIFI_AP);

    // Create the Wi-Fi network
    WiFi.softAP("ESP32-Setup", "12345678");

    Serial.println("Access Point Started!");

    Serial.print("SSID: ");
    Serial.println("ESP32-Setup");

    Serial.print("Password: ");
    Serial.println("12345678");

    Serial.print("AP IP Address: ");
    Serial.println(WiFi.softAPIP());

startConfigurationServer();}


void handleDashboard()
{
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    String ledState = digitalRead(LED_PIN) ? "ON" : "OFF";

    String html = R"rawliteral(
<!DOCTYPE html>
<html>

<head>

<title>ESP32 Dashboard</title>

<meta name="viewport" content="width=device-width, initial-scale=1">

<style>

body{
    font-family: Arial;
    text-align:center;
    margin-top:40px;
}

.card{
      width:450px;
    max-width:90%;
    margin:auto;
    border:1px solid #ccc;
    border-radius:10px;
    padding:20px;
}

button{
    padding:10px 20px;
    margin-top:20px;
}

</style>

</head>

<body>

<div class="card">

<h2>ESP32 Dashboard</h2>

<h3>Sensor Values</h3>

<p><b>Temperature:</b> %TEMP% °C</p>

<p><b>Humidity:</b> %HUM% %</p>

<p><b>LED:</b> %LED%</p>

<p><b>Wi-Fi:</b> %SSID%</p>

<p><b>IP:</b> %IP%</p>

<hr><br>

<h3>Scheduler</h3>

<h3>Scheduler Mode</h3>

<form action="/setMode" method="POST">

<input type="radio" name="mode" value="1" %MODE1%>
Interval

<br><br>

<input type="radio" name="mode" value="2" %MODE2%>
Alarm

<br><br>

<button type="submit">
Save Mode
</button>

</form>

<h3>Publish Interval</h3>

<form action="/setInterval" method="POST">

<input type="number"
       name="interval"
       min="1"
       value="%INTERVAL%">

seconds

<br><br>

<button type="submit">
Save Interval
</button>

</form>

<hr><br>

<h3>Current Alarms</h3>

%ALARMS%

<hr><br>

<h3>Add Alarm</h3>

<form action="/addAlarm" method="POST">

<input type="time" name="alarm">

<br><br>

<button type="submit">
Add Alarm
</button>

</form>

</div>
</body>

</html>
)rawliteral";

    if (isnan(temperature))
        html.replace("%TEMP%", "--");
    else
        html.replace("%TEMP%", String(temperature));

    if (isnan(humidity))
        html.replace("%HUM%", "--");
    else
        html.replace("%HUM%", String(humidity));

    html.replace("%LED%", ledState);
   String ssid = WiFi.SSID();
if (ssid == "")
    ssid = "Not Connected";

String ip = WiFi.localIP().toString();
if (ip == "0.0.0.0")
    ip = "Not Available";

html.replace("%SSID%", ssid);
html.replace("%IP%", ip);
html.replace("%INTERVAL%", String(publishInterval / 1000));

if (schedulerMode == 1)
{
    html.replace("%MODE1%", "checked");
    html.replace("%MODE2%", "");
}
else
{
    html.replace("%MODE1%", "");
    html.replace("%MODE2%", "checked");
}
   String alarmHtml = "";

if (alarmCount == 0)
{
    alarmHtml = "<p>No alarms configured.</p>";
}
else
{
    alarmHtml = "<ul>";

    for (int i = 0; i < alarmCount; i++)
    {
alarmHtml += "<li>";
alarmHtml += alarms[i];
alarmHtml += " ";
alarmHtml += "<a href='/deleteAlarm?index=";
alarmHtml += String(i);
alarmHtml += "' style='color:red;'>Delete</a>";
alarmHtml += "</li>";
    }

    alarmHtml += "</ul>";
}

html.replace("%ALARMS%", alarmHtml);


    server.send(200, "text/html", html);
}

void handleWiFi()
{
  int numberOfNetworks = WiFi.scanNetworks();
  String wifiOptions = "";

  Serial.print("Networks found: ");
  Serial.println(numberOfNetworks);

  for (int i = 0; i < numberOfNetworks; i++)
{
    Serial.print(i + 1);
    Serial.print(". ");
    Serial.println(WiFi.SSID(i));

    wifiOptions += "<option value='";
    wifiOptions += WiFi.SSID(i);
    wifiOptions += "'>";
    wifiOptions += WiFi.SSID(i);
    wifiOptions += "</option>";
}

    String html = R"rawliteral(
<!DOCTYPE html>
<html>

<head>

<title>ESP32 Wi-Fi Setup</title>

<meta name="viewport" content="width=device-width, initial-scale=1">

<style>

body{
    font-family:Arial;
    text-align:center;
    margin-top:40px;
}

select,
input{
    width:250px;
    padding:10px;
    margin:10px;
}

button{
    padding:10px 20px;
    margin:10px;
}

</style>

</head>

<body>

<h2>ESP32 Wi-Fi Configuration</h2>

<form action="/connect" method="POST">

SSID

<br>

<select name="ssid">

%WIFI_OPTIONS%

</select>

<br><br>

Password

<br>

<input type="password"
name="password">

<br>

<button type="submit">

Connect

</button>

</form>

</body>

</html>
)rawliteral";

    html.replace("%WIFI_OPTIONS%", wifiOptions);
    server.send(200, "text/html", html);
}

void handleConnect()
{
    Serial.println("handleConnect() called!");

    String selectedSSID = server.arg("ssid");
    String selectedPassword = server.arg("password");

      Serial.print("SSID: ");
      Serial.println(selectedSSID);

      Serial.print("Password: ");
      Serial.println(selectedPassword);
    

    server.send(200, "text/html",
             "<h2>Connecting...</h2>"
              "<p>The ESP32 is connecting to your Wi-Fi.</p>");


    delay(1000);

    connectToSelectedWiFi(selectedSSID, selectedPassword);

}


void connectToSelectedWiFi(String selectedSSID, String selectedPassword)
{
    Serial.println();
    Serial.println("Stopping Access Point...");

    WiFi.softAPdisconnect(true);

    WiFi.mode(WIFI_STA);

    Serial.print("Connecting to ");
    Serial.println(selectedSSID);

    WiFi.begin(selectedSSID.c_str(), selectedPassword.c_str());

    unsigned long startTime = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - startTime < 15000)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();

 if (WiFi.status() == WL_CONNECTED)
{
    preferences.putString("ssid", selectedSSID);
    preferences.putString("password", selectedPassword);

    Serial.println("Wi-Fi credentials saved!");

    Serial.println("Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Dashboard: http://");
    Serial.println(WiFi.localIP());
    setupTime();
    startDashboardServer();
    connectMQTT();
    

    if (mqttClient.connected())
    {
        publishSensorData();
    }
    else
    {
        Serial.println("MQTT connection failed!");
    }
}
else
{
    Serial.println("Wi-Fi connection failed!");
}




}

void autoConnect()
{
    String savedSSID = preferences.getString("ssid", "");
    String savedPassword = preferences.getString("password", "");

    if (savedSSID != "")
    {
        Serial.println("Saved Wi-Fi found.");

        connectToSelectedWiFi(savedSSID, savedPassword);

        if (WiFi.status() == WL_CONNECTED)
        {
            return;
        }
    }

    Serial.println("Starting configuration portal...");
   // connectToWiFi();
}



void publishSensorData()
{
    if (!mqttClient.connected())
    {
        return;
    }

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (!isnan(temperature) && !isnan(humidity))
    {
        String tempString = String(temperature);
        String humString = String(humidity);

        mqttClient.publish("home/temperature", tempString.c_str());
        mqttClient.publish("home/humidity", humString.c_str());

        Serial.print("Temperature: ");
        Serial.print(tempString);
        Serial.println(" °C");

        Serial.print("Humidity: ");
        Serial.print(humString);
        Serial.println(" %");

        Serial.println("Periodic values published!");
        Serial.println();
    }
}

void setupTime()
{
    Serial.println("Synchronizing time...");

    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

    struct tm timeinfo;

    while (!getLocalTime(&timeinfo))
    {
        Serial.print(".");
        delay(500);
    }

    Serial.println();
    Serial.println("Time synchronized!");
}

void printCurrentTime()
{
    struct tm timeinfo;

    if (getLocalTime(&timeinfo))
    {
        Serial.printf("%02d:%02d:%02d\n",
                      timeinfo.tm_hour,
                      timeinfo.tm_min,
                      timeinfo.tm_sec);
    }
    else
    {
        Serial.println("Failed to obtain time");
    }
}


void parseAlarms()
{
    alarmCount = 0;

    int start = 0;

    while (start < alarmList.length() && alarmCount < MAX_ALARMS)
    {
        int comma = alarmList.indexOf(',', start);

        if (comma == -1)
        {
            alarms[alarmCount++] = alarmList.substring(start);
            break;
        }

        alarms[alarmCount++] = alarmList.substring(start, comma);

        start = comma + 1;
    }

    Serial.println("Parsed alarms:");

    for (int i = 0; i < alarmCount; i++)
    {
        Serial.print(i + 1);
        Serial.print(". ");
        Serial.println(alarms[i]);
    }
}

void checkAlarms()
{
    struct tm timeinfo;

    if (!getLocalTime(&timeinfo))
    {
        return;
    }

    char currentTime[9];

    sprintf(currentTime,
            "%02d:%02d:%02d",
            timeinfo.tm_hour,
            timeinfo.tm_min,
            timeinfo.tm_sec);

    String now = String(currentTime);

    // Reset when the time changes
    if (lastTriggeredAlarm != "" && lastTriggeredAlarm != now)
    {
        lastTriggeredAlarm = "";
    }
  
    for (int i = 0; i < alarmCount; i++)
    {
        if (alarms[i] == now && lastTriggeredAlarm != now)  
        {
            lastTriggeredAlarm = now;

            Serial.print("Alarm matched: ");
            Serial.println(now);

            publishSensorData();
        }
    }
}


void checkInterval()
{
    if (millis() - lastPublish >= publishInterval)
    {
        lastPublish = millis();

        publishSensorData();
    }
}

void startDashboardServer()
{
    

    server.on("/", []()
{
    if (WiFi.status() == WL_CONNECTED)
        handleDashboard();
    else
        handleWiFi();
});

server.on("/addAlarm", HTTP_POST, handleAddAlarm);
server.on("/deleteAlarm", HTTP_GET, handleDeleteAlarm);
server.on("/setMode", HTTP_POST, handleSetMode);
server.on("/setInterval", HTTP_POST, handleSetInterval);
    server.begin();

    Serial.println("Dashboard Server Started");
}

void startConfigurationServer()
{
  

    server.on("/", handleWiFi);

    server.on("/connect", HTTP_POST, handleConnect);

    server.begin();

    Serial.println("Configuration Server Started");
}



void handleAddAlarm()
{
    String newAlarm = server.arg("alarm");

    newAlarm += ":00";

    if (alarmList == "")
    {
        alarmList = newAlarm;
    }
    else
    {
        alarmList += ",";
        alarmList += newAlarm;
    }

    preferences.putString("alarms", alarmList);

    parseAlarms();
    if (mqttClient.connected())
{
    mqttClient.publish(
        "home/settings/alarms",
        alarmList.c_str()
    );
}

    server.sendHeader("Location", "/");
    server.send(303);
}



void handleDeleteAlarm()
{
    int index = server.arg("index").toInt();

    if (index < 0 || index >= alarmCount)
    {
        server.send(400, "text/plain", "Invalid alarm index");
        return;
    }

    // Shift alarms to the left
    for (int i = index; i < alarmCount - 1; i++)
    {
        alarms[i] = alarms[i + 1];
    }

    alarmCount--;

    // Rebuild alarmList
    alarmList = "";

    for (int i = 0; i < alarmCount; i++)
    {
        if (i > 0)
            alarmList += ",";

        alarmList += alarms[i];
    }

    // Save to flash memory
    preferences.putString("alarms", alarmList);

    // Refresh alarms array
    parseAlarms();
    if (mqttClient.connected())
{
    mqttClient.publish(
        "home/settings/alarms",
        alarmList.c_str()
    );
}

    // Go back to dashboard
    server.sendHeader("Location", "/");
    server.send(303);
}

void handleSetMode()
{
    schedulerMode = server.arg("mode").toInt();

    preferences.putInt("mode", schedulerMode);

    if (mqttClient.connected())
    {
        mqttClient.publish(
            "home/settings/mode",
            String(schedulerMode).c_str()
        );
    }

    Serial.print("New scheduler mode: ");
    Serial.println(schedulerMode);

    server.sendHeader("Location", "/");
    server.send(303);
}

void handleSetInterval()
{
    int interval = server.arg("interval").toInt();

    if (interval < 1)
    {
        interval = 1;
    }

    publishInterval = interval * 1000;

    preferences.putULong("interval", publishInterval);
    if (mqttClient.connected())
{
    mqttClient.publish(
        "home/settings/interval",
        String(interval).c_str()
    );
}

    Serial.print("New publish interval: ");
    Serial.print(interval);
    Serial.println(" seconds");

    server.sendHeader("Location", "/");
    server.send(303);
}



void setup() {
  Serial.begin(115200);
  delay(3000);
  preferences.begin("settings", false);


  publishInterval = preferences.getULong("interval", 5000);
  alarmList = preferences.getString("alarms", "");
  schedulerMode = preferences.getInt("mode", 1);

  Serial.print("Loaded scheduler mode: ");
  Serial.println(schedulerMode);
  parseAlarms();

  Serial.print("Loaded alarms: ");
  Serial.println(alarmList);

  Serial.print("Loaded publish interval: ");
  Serial.print(publishInterval / 1000);
  Serial.println(" seconds");


  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

dht.begin();
delay(2000);

secureClient.setCACert(root_ca);

mqttClient.setServer(mqtt_server, mqtt_port);

mqttClient.setCallback(callback);

autoConnect();
}

void loop()
{

    server.handleClient();

    mqttClient.loop();

if (schedulerMode == 1)
{
    checkInterval();
}
else if (schedulerMode == 2)
{
    if (millis() - lastAlarmCheck >= 1000)
    {
        lastAlarmCheck = millis();

        checkAlarms();
    }
}

    // if (millis() - lastClockPrint >= 1000)    //print the clock of the NTP periodically
    // {
    //     lastClockPrint = millis();
    //     printCurrentTime();
    // }
    //checkInterval();
}