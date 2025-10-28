//PROJECT MAIN CODE


#include <OneWire.h>
#include <DallasTemperature.h>

#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

int Vibration_Pin = A0; 
int Vibration_Value = 0;


// Data wire is plugged into digital pin 2 on the Arduino
#define ONE_WIRE_BUS 2

// Setup a oneWire instance to communicate with any OneWire device
OneWire oneWire(ONE_WIRE_BUS);  

// Pass oneWire reference to DallasTemperature library
DallasTemperature sensors(&oneWire);


LiquidCrystal_I2C lcd(0x27,16,2);  // set the LCD address to 0x27 for a 16 chars and 2 line display

void setup(void)
{
  sensors.begin();  // Start up the library
  Serial.begin(9600);

  lcd.init();                      // initialize the lcd 
  lcd.init();
  // Print a message to the LCD.
  lcd.backlight();
  Serial.begin(9600);
 pinMode(LED_BUILTIN, OUTPUT);
}

void loop(void)
{ 
  // Send the command to get temperatures
  sensors.requestTemperatures(); 

  //print the temperature in Celsius
  Serial.print("T: ");
  Serial.print(sensors.getTempCByIndex(0));
  //Serial.print((char)176);//shows degrees character
  Serial.println(" C  ");

  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(sensors.getTempCByIndex(0));
  lcd.print("C ");
  delay(1000);
  
  //print the temperature in Fahrenheit
  //Serial.print((sensors.getTempCByIndex(0) * 9.0) / 5.0 + 32.0);
  //Serial.print((char)176);//shows degrees character
  //Serial.println("F");

   Vibration_Value = analogRead(Vibration_Pin);
  Serial.print(Vibration_Value);

  lcd.setCursor(9,0);
  lcd.print("V:");
  //lcd.print(Vibration_Value);

  if(Vibration_Value>=800 && Vibration_Value<1000)
  {
    Serial.println(" Normal");
    lcd.print("Norml");
  }
  else if(Vibration_Value>=600 && Vibration_Value<800)
  {
    Serial.println(" Risky");
    lcd.print("Risky");
  }
  else if(Vibration_Value>=0 && Vibration_Value<600)
  {
    Serial.println(" Faulty");
    lcd.print("Fault");
  }

  delay(2000);
  
}