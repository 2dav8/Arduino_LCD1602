#include <bluefruit.h>

BLEUart bleuart;

void startAdv();

void setup()
{
  Serial.begin(115200);
  while (!Serial) delay(10);

  Serial.println("Feather BLE UART starting...");

  Bluefruit.begin();
  Bluefruit.setName("DooZ_01");

  bleuart.begin();

  // Start advertising
  startAdv();
}

void loop() {
  if (bleuart.available())
  {
    String msg = "";

    while (bleuart.available())
    {
      char c = bleuart.read();
      msg += c;
    }

    Serial.print("Reçu BLE: ");
    Serial.println(msg);
  }

}

void startAdv()
{
  Bluefruit.Advertising.addService(bleuart);
  Bluefruit.Advertising.addName();

  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.setInterval(32, 244);
  Bluefruit.Advertising.start();
}
