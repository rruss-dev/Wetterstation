//hier werden notwendige Funktionsbausteine aus Libraries eingefügt
#include <DHT.h>
#include <DHT_U.h>
#include <Adafruit_Sensor.h>
#include <ETH.h>
#include <WiFi.h> //Internet
#include <WiFiAP.h> //Internet
#include <WiFiClient.h> //Internet
#include <WiFiGeneric.h> //Internet
#include <WiFiMulti.h> //Internet
#include <WiFiScan.h> //Internet
#include <WiFiServer.h> //Internet
#include <WiFiSTA.h> //Internet
#include <WiFiType.h> //Internet
#include <WiFiUdp.h> //Internet
#include <HTTPClient.h> //notwendig für Verknüpfung mit der Datenbank etc.
#include <Wire.h>
#include <LiquidCrystal_I2C.h> //I2C Display

//
LiquidCrystal_I2C lcd(0x27, 16, 2); 
 

const char* ssid     = "WIFI-Name";
const char* password = "WIFI-Passwort";
//Die Domain mit Pfad 
const char* serverName = "http://example.com/submit-data.php"; //Hier muss die URL der Datenbank eingetragen werden

String apiKeyValue = "apiKey";
String sensorName = "Sensor";
String sensorLocation = "Location";



#define DHTPIN 18 
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

//Definition der Pins und Variablen
int sensorwert;
int taster = 2;
int taster2= 25;
int tasterstatus = 0;
int Zustand = 0;
int sensorWert = 0;
int eingang = 4;  
int sensorReading = digitalRead(26);
int ZustandRegen = 0;

//hier beginnt das Setup.
void setup() 
{ 
  pinMode(sensorReading, INPUT); 
  pinMode(taster, INPUT_PULLUP);
  pinMode(taster2, INPUT);
  Serial.begin(115200);
  
  lcd.init(); 

  lcd.backlight(); 
  
 
  // We start by connecting to a WiFi network

    Serial.println();
    Serial.println();
    Serial.print("Connecting to ");
    Serial.println(ssid);

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("");
    Serial.println("WiFi connected");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.println();
    Serial.println();
    Serial.println();
    Serial.println();

    dht.begin();
    Serial.println(F("DHT22 test!"));
}


void Regen(){
  int sensorReading = digitalRead(26);
  Serial.print("Regensensorwert:");
  Serial.println(sensorReading);
 
 if (sensorReading = 0){    // Sensorwert 0 = Regen
    Serial.println("Regen");
 }
 else {  // Sensorwert 1 = kein Regen 
    Serial.println("kein Regen");
  }
  delay(100);  // Wartezeit für die nächste Messung
}

void RegenLCD(){
  int ZustandRegen = digitalRead(34);
  
  lcd.setCursor(0, 1);
  if (sensorReading = 0){
    lcd.print("Es regnet");
  }
  if (sensorReading = 1){
  lcd.print("Es regnet nicht");
}
}

void RegenLCD2(){
  ZustandRegen = digitalRead(taster2);
  Serial.print("Regenknopfstatus:");
  Serial.println(ZustandRegen);
  lcd.setCursor(0, 1);
  
  digitalRead(taster2);
  if (taster2 == HIGH) {
    ZustandRegen++;
  }
  if (ZustandRegen == 0){
    lcd.print("Es regnet");
  }
  if (ZustandRegen == 1){
    lcd.print("Es regnet nicht");


    delay(10000);
    lcd.clear();
    ZustandRegen == 0;
}
}

void Temperatur(){
   // Warte ein paar Sekunden zwischen Messungen
  delay(500);

  // Ablesen von Temperatur und Luftfeuchte dauert ca. 250 ms!
  // Daten können bis zu 2 sek alt sein
  float h = dht.readHumidity();
  // Temperatur in Celsius
  float t = dht.readTemperature();
  // Temperatur in Fahrenheit
  // Der Parameter true gibt an, dass die Temperatur in Fahrenheit zurückgegeben werden soll
  float f = dht.readTemperature(true);

  // Prüfen, ob die Messung erfolgreich war (Neustart wenn nicht)
  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }

  // Berechnung des Heat Index in Fahrenheit
  float hif = dht.computeHeatIndex(f, h);
  // Berechnung des Heat Index in Celsius
  float hic = dht.computeHeatIndex(t, h, false);

  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print(F("%  Temperature: "));
  Serial.print(t);
  Serial.print(F("°C "));
  Serial.print(f);
  Serial.print(F("°F  Heat index: "));
  Serial.print(hic);
  Serial.print(F("°C "));
  Serial.print(hif);
  Serial.println(F("°F"));
}


void Lcd_Celsius (float x)
{ 
    lcd.setCursor(0, 0);
    lcd.print(x);
      lcd.print("-Grad Celsius");
}


//Umrechnung auf Fahrenheit und daten abgeben auf dem LCD display
void Lcd_Fahrenheit (float z)
{
    lcd.setCursor(0, 0);
    lcd.print(z);
    lcd.print("-Fahrenheit");
}


//Knopf für Celsius
void CelDisplayState()
{
  Serial.print ("Taster Zustand ");
  Serial.println(Zustand);
  digitalRead(taster);
  if (digitalRead(taster) == HIGH)
  {
      Zustand ++;
  }
  if (Zustand == 1)
  {
     delay(500);
     float t = dht.readTemperature();  
     Lcd_Celsius(t);
  }
   if (Zustand ==2)
  {
    lcd.clear();
    Zustand++;
  }
}
//Knopf für Fahrenheit
void FahDisplayState()
{
  if (Zustand == 3)
  {
    delay(500);
    float f = dht.readTemperature(true);
    Lcd_Fahrenheit(f);
  }
  if (Zustand ==4)
  {
     lcd.clear();
  }
}

void Luftfeucht_LCD(){
  float h = dht.readHumidity();
  
  if (Zustand ==7)
{
  lcd.setCursor(0, 0);
  delay(500);
  lcd.print(h);
  lcd.println("%   rF");
}
  if (Zustand ==8)
  {
     lcd.clear();
     Zustand = 0;
  }
}

void UV()
{
  sensorWert =analogRead(eingang);
  Serial.print("Sensorwert = " ); 
  Serial.println(sensorWert);
      
  if (sensorWert  <= 16)
  {
    lcd.setCursor(0, 0);
    lcd.print("Uv Index = 1");
  }
  else if (sensorWert >= 17 && sensorWert <=47)
  {
  lcd.setCursor(0, 0);
    lcd.print("Uv Index = 2");
  }
  else if (sensorWert >= 48 && sensorWert <=63)
  {
    lcd.setCursor(0, 0);
    lcd.print("Uv Index = 3");
  }
  else if (sensorWert >= 64 && sensorWert <=79)
  {
    lcd.setCursor(0, 0);
    lcd.print("Uv Index = 4");
  }
  else if (sensorWert >= 80 && sensorWert <=96)
  {
    lcd.setCursor(0, 0);
    lcd.print("Uv Index = 5");
  }
  else if (sensorWert >= 96 && sensorWert <=111)
  {
    lcd.setCursor(0, 0);
    lcd.print("Uv Index = 6");
  }
  else if (sensorWert >= 112 && sensorWert <=127)
  {
    lcd.setCursor(0, 0);
    lcd.print("Uv Index = 7");
  }
  else if (sensorWert >= 128 && sensorWert <=143)
  {
    lcd.setCursor(0, 0);
    lcd.print("Uv Index = 8");
  }
  else if (sensorWert >= 144 && sensorWert <=155)
  {
    lcd.setCursor(0, 0);
    lcd.print("Uv Index = 9");
  }
  else if (sensorWert >= 156 && sensorWert <=160)
  {
    lcd.setCursor(0, 0);
    lcd.print("Uv Index = 10");
  }
  else if (sensorWert >= 161)
  {    
    lcd.setCursor(0, 0);
    lcd.print("Uv Index = 11+");  } 
}

void UVDruck()
{
if (Zustand ==5)
{
  delay(500);
  UV();
}
  if (Zustand ==6)
  {
     lcd.clear();
  }
}

void Datenbank(){
  if(WiFi.status()== WL_CONNECTED){
    HTTPClient http;
    
    http.begin(serverName);
    
    // Spezifizieren Sie den HTTP-Header
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");
    
    // Vorbereiten der HTTP POST request data
    String httpRequestData = "api_key=" + apiKeyValue + "&sensor=" + sensorName
                          + "&location=" + sensorLocation + "&value1=" + String(dht.readTemperature())
                          + "&value2=" + String(dht.readHumidity()) + "&value3=" + String(dht.readTemperature(true)) + "";
    Serial.print("httpRequestData: ");
    Serial.println(httpRequestData);

    int httpResponseCode = http.POST(httpRequestData);
        
    if (httpResponseCode>0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
    }
    else {
      Serial.print("Error code: ");
      Serial.println(httpResponseCode);
    }
    // Schließen der Verbindung
    http.end();
  }
  else {
    Serial.println("WiFi Disconnected");
  }
  //Sende einen HTTP POST Request alle 30 Sekunden
  delay(5000);  
}

void loop() 
{
  Temperatur();
  Regen();
  RegenLCD2();
  UVDruck();
  Luftfeucht_LCD();
  CelDisplayState(); 
  FahDisplayState();
  Datenbank();
}
