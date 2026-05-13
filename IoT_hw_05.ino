#include <ArduinoBLE.h>

// Number of attempts to start BLE
const int MAX_BLE_ATTEMPTS = 5;

void setup() {
  Serial.begin(115200);
  while (!Serial);

  Serial.println("Starting BLE Scanner...");

  // Multiple attempts to start BLE
  int attempt = 0;
  bool started = false;

  while (attempt < MAX_BLE_ATTEMPTS && !started) {
    Serial.print("Initializing BLE (attempt ");
    Serial.print(attempt + 1);
    Serial.println(")...");

    if (BLE.begin()) {
      started = true;
      Serial.println("BLE Initialized Successfully!");
    } else {
      Serial.println("BLE Init FAILED!");
      attempt++;
      delay(1000); // wait before retry
    }
  }

  if (!started) {
    Serial.println("ERROR: Could not start BLE after several attempts!");
    while (1); // stop execution
  }

  // Start scanning
  BLE.scan();
  Serial.println("Scanning for BLE devices...");
}

void loop() {
  // Check if a peripheral has been discovered
  BLEDevice peripheral = BLE.available();

  if (peripheral) {
    Serial.println("Discovered a peripheral");
    Serial.println("-----------------------");

    // Print address
    Serial.print("Address: ");
    Serial.println(peripheral.address());

    // Print the local name
    if (peripheral.hasLocalName()) {
      Serial.print("Local Name: ");
      Serial.println(peripheral.localName());
    }

    // Print advertised services
    if (peripheral.hasAdvertisedServiceUuid()) {
      Serial.print("Service UUIDs: ");
      for (int i = 0; i < peripheral.advertisedServiceUuidCount(); i++) {
        Serial.print(peripheral.advertisedServiceUuid(i));
        Serial.print(" ");
      }
      Serial.println();
    }

    // Print signal strength
    Serial.print("RSSI: ");
    Serial.println(peripheral.rssi());

    Serial.println();
  }
}
