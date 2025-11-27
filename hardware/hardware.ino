#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <SPI.h>
#include <MFRC522.h>

#include "secrets.h"   // Contains WIFI_SSID, WIFI_PASS, BLYNK_AUTH

//  PIN DEFINITIONS 
#define RST_PIN D1
#define SS_PIN  D2

MFRC522 rfid(SS_PIN, RST_PIN);
WidgetTerminal terminal(V1);

//  ITEM CATALOG 
struct Item {
  String uid;
  String name;
  float price;
};

Item catalog[] = {
  {"139E020E", "Jam", 30.00},
};

const int CATALOG_SIZE = sizeof(catalog) / sizeof(catalog[0]);

//  CART DATA 
String cartList = "";
float total = 0.0;
int itemCount = 0;

void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();

  //  CONNECT TO WiFi 
  Serial.println("Initializing WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  //  CONNECT TO BLYNK 
  Blynk.config(BLYNK_AUTH);
  Blynk.connect(10000);

  if (Blynk.connected()) {
    Serial.println("Connected to Blynk!");
    terminal.println("Smart trolley connected to Blynk.");
    terminal.flush();
  } else {
    Serial.println("⚠️ Blynk not connected, running offline.");
  }

  Blynk.virtualWrite(V2, total);
  Blynk.virtualWrite(V3, itemCount);
}

void loop() {
  Blynk.run();

  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
    return;

  String uidStr = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uidStr += "0";
    uidStr += String(rfid.uid.uidByte[i], HEX);
  }
  uidStr.toUpperCase();

  Serial.print("Card UID: ");
  Serial.println(uidStr);

  if (Blynk.connected()) {
    Blynk.virtualWrite(V4, "UID: " + uidStr);
  }

  int idx = findInCatalog(uidStr);
  if (idx >= 0) {
    addItemToCart(catalog[idx]);
  } else {
    Serial.println("Unrecognized tag: " + uidStr);
    if (Blynk.connected()) {
      terminal.println("Unknown tag: " + uidStr);
      terminal.flush();
    }
  }

  rfid.PICC_HaltA();
  delay(800);
}

//  FIND ITEM IN CATALOG 
int findInCatalog(String uid) {
  for (int i = 0; i < CATALOG_SIZE; i++) {
    if (uid == catalog[i].uid) return i;
  }
  return -1;
}

//  ADD ITEM TO CART 
void addItemToCart(Item it) {
  cartList += it.name + " - Rs " + String(it.price, 2) + "\n";
  total += it.price;
  itemCount++;

  Serial.println("Added: " + it.name);
  Serial.println("Total: Rs " + String(total, 2));

  if (Blynk.connected()) {
    terminal.println("Added: " + it.name);
    terminal.println("Total: Rs " + String(total, 2));
    terminal.flush();
    Blynk.virtualWrite(V2, total);
    Blynk.virtualWrite(V3, itemCount);
    Blynk.virtualWrite(V4, it.name);
  }
}

//  RESET BUTTON 
BLYNK_WRITE(V5) {
  int val = param.asInt();
  if (val == 1) clearCart();
}

//  CLEAR CART 
void clearCart() {
  cartList = "";
  total = 0.0;
  itemCount = 0;

  Serial.println("Cart cleared.");

  if (Blynk.connected()) {
    terminal.println("Cart cleared.");
    terminal.flush();
    Blynk.virtualWrite(V2, total);
    Blynk.virtualWrite(V3, itemCount);
    Blynk.virtualWrite(V4, "Cart cleared");
  }
}
