#include <bluefruit.h>
#include <DFRobot_RGBLCD1602.h>
#include <Adafruit_NeoPixel.h>

#define MAX_ARGS 5
#define ARG_LEN 16

struct Command{
  char type[16];
  int argc;
  char argv[MAX_ARGS][ARG_LEN];
};

BLEUart bleuart;
Command recievedCMD;
DFRobot_RGBLCD1602 lcd(0x6B, 16, 2);
Adafruit_NeoPixel pixel(1, 8, NEO_GRB + NEO_KHZ800);

const char device_Name[10] = "DooZ_01";

// Prototypes
void listenBleUART(void);
void listenSerial(void);
void startAdv();
void parseCommand(String input, Command &cmd);
void runCommand(void);

void setup() {

  // Serial Initialisation
  Serial.begin(115200);
  while (!Serial) delay(10);
  Serial.println("Feather BLE UART starting...");

  // Bluetooth Module Initialisation
  Bluefruit.begin();
  Bluefruit.setName(device_Name);
  bleuart.begin();
  startAdv();

  // LCD Initialisation
  lcd.init();
  lcd.setBacklight(true);
  
  // NeoPixel Initialisation
  pixel.begin();
}

void loop() {
  
  listenBleUART();

  listenSerial();

}

void listenBleUART(void){
  if (bleuart.available())
  {
    String msg = "";

    char firstByte = bleuart.read();

    if (firstByte == '/'){
      while(bleuart.available()){
        char c = bleuart.read();
        msg += c;
      }

      parseCommand(msg, recievedCMD);

      runCommand();

      Serial.print("[CMD] Serveur: ");
      Serial.print(recievedCMD.type);
      Serial.print(" ");

      for (int i = 0; i < recievedCMD.argc; i++){
        Serial.print(recievedCMD.argv[i]);
        Serial.print(" ");
      }
      Serial.println(" ");
    }
    else{
      msg += firstByte;
      while (bleuart.available())
      {
        char c = bleuart.read();
        msg += c;
      }
      Serial.print("Serveur: ");
      Serial.println(msg);
      printLCD("Srv: " + msg);
    }
  }
}

void listenSerial(void){
  if(Serial.available())
  {
    String msg = "";
    while (Serial.available())
    {
      char c = Serial.read();
      msg += c;
    }
    String str = "Me: " + msg;
    str.trim();

    bleuart.print(msg);
    Serial.println(str);
    printLCD(str);
  }
}

void printLCD(const String& msg)
{
    static String line0 = "";
    static String line1 = "";

    line0 = line1;
    line1 = msg;

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print(line0.substring(0, 16));

    lcd.setCursor(0, 1);
    lcd.print(line1.substring(0, 16));
}

void startAdv()
{
  Bluefruit.Advertising.addService(bleuart);
  Bluefruit.Advertising.addName();

  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.setInterval(32, 244);
  Bluefruit.Advertising.start();
}

void parseCommand(String input, Command &cmd)
{
  input.trim();

  int i = 0;
  int argIndex = 0;

  cmd.argc = 0;

  while (i < input.length())
  {
    while (i < input.length() && input[i] == ' ') i++;

    String msg = "";

    while (i < input.length() && input[i] != ' ')
    {
      msg += input[i];
      i++;
    }

    if (cmd.argc == 0)
    {
      msg.toCharArray(cmd.type, sizeof(cmd.type));
    }
    else
    {
      msg.toCharArray(cmd.argv[cmd.argc - 1], ARG_LEN);
    }
    cmd.argc++;

    if (cmd.argc > MAX_ARGS) 
    {
      Serial.println("Too many Args !");
      break;
    }
  }
  cmd.argc--;
}

void runCommand(void){

  if (strcmp(recievedCMD.type, "setLED") == 0){

    if (recievedCMD.argc == 3)
    {

      uint8_t red = (uint8_t)atoi(recievedCMD.argv[0]);
      uint8_t green = (uint8_t)atoi(recievedCMD.argv[1]);
      uint8_t blue = (uint8_t)atoi(recievedCMD.argv[2]);

      pixel.setPixelColor(0, pixel.Color(red,green,blue));
      pixel.show();
    }
  }
}
