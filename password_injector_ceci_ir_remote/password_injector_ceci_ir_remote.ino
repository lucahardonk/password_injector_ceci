#include <IRremote.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <at24c256.h>  // Include the correct EEPROM library for AT24C256

// Define the LCD I2C address and dimensions
LiquidCrystal_I2C lcd(0x27, 16, 2);  // 0x27 is a common I2C address for 16x2 displays, change if necessary

const int RECV_PIN = 4;
IRrecv irrecv(RECV_PIN);
decode_results results;

// Initialize EEPROM for AT24C256 (32kB) at address 0x50
AT24C256 eprom(AT24C_ADDRESS_0);

// Password data structure
struct Password {
  char title[16];
  char username[30];
  char password[40];
};

// Function prototypes
void writePassword(int address, const Password& data);
bool readPassword(int address, Password& data);

void setup() {
  
  Wire.begin();

  Serial.begin(9600);
  while (!Serial); // Leonardo: wait for Serial Monitor
  Serial.println("start");
  
  // Initialize the IR receiver
  irrecv.enableIRIn();
  irrecv.blink13(true);

  Serial.println("ir initialized");
  delay(100); 

  // Check EEPROM connection by reading a byte
  uint8_t byte = eprom.read(0);
  if (eprom.getLastError() != 0) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("EEPROM Error");
  }

  Serial.println("eeprom initialized");
  delay(100); 

   // Initialize the LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Password");
  lcd.setCursor(0, 1);
  lcd.print("Injector");

  Serial.println("lcd initialized");
  delay(100); 



   
  Serial.println("endsetup");
  delay(100);
}

void loop() {
  if (irrecv.decode(&results)) {
    String command = String(results.value, HEX);
    if (command != "ffffffff") {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Command:");
      lcd.setCursor(0, 1);
      lcd.print(command);
      Serial.println(command);

      if (command == "ff22dd") {
        Password myPassword = { "MyTitle", "MyUsername", "MySecretPass" };
        writePassword(0, myPassword);  // Writes the struct starting at address 0
        Serial.println("inserted_password_index 0");
      } else if (command == "ff1ae5") {
        Password retrievedPassword;
        if (readPassword(0, retrievedPassword)) {
          // Successfully read the password
          Serial.println(retrievedPassword.title);
          Serial.println(retrievedPassword.username);
          Serial.println(retrievedPassword.password);
        } else {
          Serial.println("Error reading EEPROM");
        }
      } 
      
      
      else if (command == "ffa25d") {
        Password myPassword = { "ceci title", "luca", "hardonk" };
        writePassword(100, myPassword);  // Writes the struct starting at address 0
        Serial.println("inserted_password_index 0");
      } else if (command == "ff9a65") {
        Password retrievedPassword;
        if (readPassword(100, retrievedPassword)) {
          // Successfully read the password
          Serial.println(retrievedPassword.title);
          Serial.println(retrievedPassword.username);
          Serial.println(retrievedPassword.password);
        } else {
          Serial.println("Error reading EEPROM");
        }
      }


      else {
        Serial.println("command not found");
      }
    }
    irrecv.resume();
  }
}

// Write the password to EEPROM
void writePassword(int address, const Password& data) {
  eprom.put(address, data);  // Use the 'put' method for writing structured data
}

// Read the password from EEPROM
bool readPassword(int address, Password& data) {
  eprom.get(address, data);            // Use the 'get' method for reading structured data
  return (eprom.getLastError() == 0);  // Return true if there were no errors
}
