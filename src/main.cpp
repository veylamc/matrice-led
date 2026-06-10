/*#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

// ===== WIFI =====
const char* ssid = "youpilab_fibre 2G";
const char* password = "Washingi_loV3_yl2025Fibre#Cit1"
// ===== MQTT =====
const char* mqtt_server = "51.75.35.138";
const int mqtt_port = 1883;
const char* mqtt_user = "youpilab_iot";
const char* mqtt_pass = "rootAdmin";

const char* topic_text =
"youpilab/devices/AIR9ADCB/display_text";

// ===== MATRICE LED =====
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4
#define CS_PIN 5

MD_Parola display =
MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

WiFiClient espClient;
PubSubClient client(espClient);

String texte = "SALUT";

// ===== RECEPTION MQTT =====
void callback(char* topic, byte* payload, unsigned int length)
{
  String message = "";

  for (int i = 0; i < length; i++)
  {
    message += (char)payload[i];
  }

  texte = message;

  Serial.println("Texte reçu :");
  Serial.println(texte);
}

// ===== CONNEXION WIFI =====
void setup_wifi()
{
  delay(10);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("WiFi connecté");
}

// ===== RECONNEXION MQTT =====
void reconnect()
{
  while (!client.connected())
  {
    Serial.println("Connexion MQTT...");

    if (client.connect(
      "ESP32_LED",
      mqtt_user,
      mqtt_pass))
    {
      Serial.println("MQTT connecté");

      client.subscribe(topic_text);
    }
    else
    {
      delay(5000);
    }
  }
}

void setup()
{
  Serial.begin(115200);

  display.begin();
  display.setIntensity(5);
  display.displayClear();

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop()
{
  /*if (!client.connected())
  {
    reconnect();
  }
*/
 /* client.loop();

  if (display.displayAnimate())
  {
    display.displayText(
      texte.c_str(),
      PA_CENTER,
      100,
      0,
      PA_SCROLL_LEFT,
      PA_SCROLL_LEFT
    );
  }
}*/
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

// ================= WIFI =================
const char* ssid = "REDMI15C";
const char* password = "12345678";

// ================= YOUIPILAB API =================
const String BASE_URL = "https://iot.youpilab.com/api";
const String APP_ID   = "led30884";
const String APP_KEY  = "65f2b7bc";

// ================= MATRICE LED =================
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4
#define CS_PIN 5

MD_Parola display = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

// ================= VARIABLES =================
String texte = "SALUT JE M'APPELLE JEAN MARIE";
bool defilement = true;

// ================= WIFI =================
void setup_wifi()
{
  delay(10);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connecté");
  Serial.println(WiFi.localIP());
}

// ================= API CONTROL =================
void checkControls()
{
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;

  String url = BASE_URL + "/controls/get?APP_ID=" + APP_ID + "&APP_KEY=" + APP_KEY;

  http.begin(url);

  int httpCode = http.GET();

  if (httpCode == 200)
  {
    String payload = http.getString();
    Serial.println("Réponse API:");
    Serial.println(payload);

    StaticJsonDocument<1024> doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (!error)
    {
      if (doc.is<JsonArray>())
      {
        // ================= CAS ARRAY =================
        JsonArray arr = doc.as<JsonArray>();

        String lastValue = "";

        for (JsonVariant v : arr)
        {
          lastValue = v.as<String>(); // on prend le dernier état
        }

        Serial.println("Dernier état: " + lastValue);

        if (lastValue == "1")
        {
          defilement = true;
          Serial.println("LED ON (défilement activé)");
        }
        else if (lastValue == "0")
        {
          defilement = false;
          //defilement = false;

  display.displayText(
    texte.c_str(),
    PA_CENTER,
    0,
    0,
    PA_PRINT,
    PA_NO_EFFECT
  );

  display.displayReset();
          Serial.println("LED OFF (défilement arrêté)");
        }
      }
      else if (doc.is<String>())
      {
        // ================= CAS STRING =================
        String cmd = doc.as<String>();
        cmd.trim();
        cmd.toLowerCase();

        Serial.println("Commande string: " + cmd);

        if (cmd == "on")
        {
          defilement = true;
        }
        else if (cmd == "off")
        {
      //    defilement = false;
         defilement = false;

  display.displayText(
    texte.c_str(),
    PA_CENTER,
    0,
    0,
    PA_PRINT,
    PA_NO_EFFECT
  );

  display.displayReset();
        }
        else
        {
          texte = cmd;
        }
      }
    }
  }
  else
  {
    Serial.print("HTTP Error: ");
    Serial.println(httpCode);
  }

  http.end();
}

// ================= SETUP =================
void setup()
{
  Serial.begin(115200);

  display.begin();
  display.setIntensity(5);
  display.displayClear();

  setup_wifi();
}

// ================= LOOP =================
unsigned long lastCheckTime = 0;

void loop()
{
  // ============ Faire checkControls() seulement toutes les 5 secondes ============
  if (millis() - lastCheckTime > 5000)
  {
    checkControls();
    lastCheckTime = millis();
  }

  if (!defilement)
  {
    delay(50);  // Délai réduit pour pouvoir répondre rapidement aux changements
    return;
  }

  if (display.displayAnimate())
  {
    display.displayText(
      texte.c_str(),
      PA_CENTER,
      50,        // ============ Vitesse augmentée (5 au lieu de 15) ============
      0,
      PA_SCROLL_LEFT,
      PA_SCROLL_LEFT
    );
  }
  // ============ Pas de delay() ! Laissez displayAnimate() gérer le timing ============
}