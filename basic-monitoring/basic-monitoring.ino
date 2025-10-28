#include <OneWire.h>
#include <DallasTemperature.h>

#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

int Vibration_Pin = A0; 
int Vibration_Value = 0;

#define ANALOG_IN_PIN A1

// Floats for ADC voltage & Input voltage
float adc_voltage = 0.0;
float in_voltage = 0.0;
 
// Floats for resistor values in divider (in ohms)
float R1 = 30000.0;
float R2 = 7500.0; 
 
// Float for Reference Voltage
float ref_voltage = 5.0;
 
// Integer for ADC value
int adc_value = 0;


// Data wire is plugged into digital pin 2 on the Arduino
#define ONE_WIRE_BUS 2

// Setup a oneWire instance to communicate with any OneWire device
OneWire oneWire(ONE_WIRE_BUS);  

// Pass oneWire reference to DallasTemperature library
DallasTemperature sensors(&oneWire);


LiquidCrystal_I2C lcd(0x27,16,2);  // set the LCD address to 0x27 for a 16 chars and 2 line display

#include <SoftwareSerial.h>

SoftwareSerial wifiSerial(4,5);

void setup(void)
{
  sensors.begin();  // Start up the library
  Serial.begin(9600);
  //Serial.begin(9600);

  lcd.init();                      // initialize the lcd 
  lcd.init();
  // Print a message to the LCD.
  lcd.backlight();
  //Serial.begin(9600);
 pinMode(LED_BUILTIN, OUTPUT);

 wifiSerial.begin(115200);
 // Serial.print("setup");
}

void loop(void)
{ 
  // Send the command to get temperatures
  sensors.requestTemperatures(); 

  //print the temperature in Celsius
//  Serial.print("T: ");
//  Serial.print(sensors.getTempCByIndex(0));
  //Serial.print((char)176);//shows degrees character
//  Serial.println(" C  ");

  lcd.setCursor(0,0);
  lcd.print("T:");
  float temp = sensors.getTempCByIndex(0);
  lcd.print(temp);
  lcd.print("C ");
  delay(1000);
  
  //print the temperature in Fahrenheit
  //Serial.print((sensors.getTempCByIndex(0) * 9.0) / 5.0 + 32.0);
  //Serial.print((char)176);//shows degrees character
  //Serial.println("F");

   Vibration_Value = analogRead(Vibration_Pin);
   //Serial.print(Vibration_Value);

  lcd.setCursor(9,0);
  lcd.print("V:");
  //lcd.print(Vibration_Value);
  float a;
  if(Vibration_Value>=852 && Vibration_Value<1000)
  {
//    Serial.println(" Normal");
    lcd.print("Norml");
    a=1;
  }
  else if(Vibration_Value>=600 && Vibration_Value<=851)
  {
    Serial.println(" Risky");
    lcd.print("Risky");
    a=2;
    get_gsm_vib();
    get_gsm1_vib();
    delay(100);
  }
  else if(Vibration_Value>=0 && Vibration_Value<600)
  {
    //Serial.println(" Faulty");
    lcd.print("Fault");
    a=3;
    get_gsm_vib1();
    get_gsm1_vib2();
    
  }

  
  if(temp >= 40){
   get_gsm_temp();
   get_gsm1_temp();
   delay(100);
  }
//  float voltage = (voltage1);
//
//  lcd.setCursor(0,1);
//  lcd.print("Vol:");
//  lcd.print(voltage);
//
//  if(voltage > 5)
//  { 
//    get_gsm_vol();
//    get_gsm1_vol();
//    delay(100);
//  }
//
//
//  delay(2000);



  // Read the Analog Input
  adc_value = analogRead(ANALOG_IN_PIN);
  
  // Determine voltage at ADC input
  adc_voltage  = (adc_value * ref_voltage) / 1024.0;
  
  // Calculate voltage at divider input
  in_voltage = adc_voltage*(R1+R2)/R2;
  float voltage1 = in_voltage - 0.4;
  
  // Print results to Serial Monitor to 2 decimal places
  //Serial.print("Input Voltage = ");
  //float voltage = (in_voltage);
  //Serial.println(voltage);
  
  // Short delay
  delay(500);

  float voltage = (voltage1);

  lcd.setCursor(0,1);
  lcd.print("Vol:");
  lcd.print(voltage);

  if(voltage > 5)
  { 
    get_gsm_vol();
    get_gsm1_vol();
    delay(100);
  }


  delay(2000);

    wifiSerial.println("start");
    wifiSerial.print("*fd1:");
    wifiSerial.print(temp);
    wifiSerial.println("*");
    wifiSerial.print("*fd2:");
    wifiSerial.print(a);
    wifiSerial.println("*");
    wifiSerial.print("*fd3:");
    wifiSerial.print(voltage);
    wifiSerial.println("*");
    wifiSerial.println("end");

     Serial.println("start");
    Serial.print("*fd1:");
    Serial.print(temp);
    Serial.println("*");
    Serial.print("*fd2:");
    Serial.print(a);
    Serial.println("*");
    Serial.print("*fd3:");
    Serial.print(voltage);
    Serial.println("*");
    Serial.println("end");
    
  
}

void get_gsm_temp() 
{
 
  Serial.println("AT+CMGD=1");    
  delay(1000);
  Serial.println("AT+CMGF=1");    
  delay(1000);  // Delay of 1 second
  Serial.println("AT+CMGS=\"+919686102495\"\r"); 
  delay(1000);
  Serial.print("Emergency ");
  Serial.print("Temprature is High ");
  Serial.print("Attend soon");
  delay(10000);
  Serial.println((char)26);
  delay(3000);
   
   
}

void get_gsm1_temp() 
{
 
  Serial.println("AT+CMGD=1");    
  delay(1000);
  Serial.println("AT+CMGF=1");    
  delay(1000);  // Delay of 1 second
  Serial.println("AT+CMGS=\"+919606174917\"\r"); 
  delay(1000);
  Serial.print("Emergency ");
  Serial.print("Temprature is High ");
  Serial.print("Attend soon");
  delay(100);
  Serial.println((char)26);
  delay(3000);
   
   
}

void get_gsm_vib() 
{
 
  Serial.println("AT+CMGD=1");    
  delay(1000);
  Serial.println("AT+CMGF=1");    
  delay(1000);  // Delay of 1 second
  Serial.println("AT+CMGS=\"+919686102495\"\r"); 
  delay(1000);
  Serial.print("Emergency ");
  Serial.print("Machine in risk ");
  Serial.print("Attend soon");
  delay(100);
  Serial.println((char)26);
  delay(3000);
   
   
}

void get_gsm1_vib() 
{
 
  Serial.println("AT+CMGD=1");    
  delay(1000);
  Serial.println("AT+CMGF=1");    
  delay(1000);  // Delay of 1 second
  Serial.println("AT+CMGS=\"+919606174917\"\r"); 
  delay(1000);
  Serial.print("Emergency ");
  Serial.print("Machine in risk ");
  Serial.print("Attend soon");
  delay(100);
  Serial.println((char)26);
  delay(3000);
   
   
}

void get_gsm_vib1() 
{
 
  Serial.println("AT+CMGD=1");    
  delay(1000);
  Serial.println("AT+CMGF=1");    
  delay(1000);  // Delay of 1 second
  Serial.println("AT+CMGS=\"+919686102495\"\r"); 
  delay(1000);
  Serial.print("Emergency ");
  Serial.print("Machine is Faulty ");
  Serial.print("Attend soon");
  delay(100);
  Serial.println((char)26);
  delay(3000);
   
   
}

void get_gsm1_vib2() 
{
 
  Serial.println("AT+CMGD=1");    
  delay(1000);
  Serial.println("AT+CMGF=1");    
  delay(1000);  // Delay of 1 second
  Serial.println("AT+CMGS=\"+919606174917\"\r"); 
  delay(1000);
  Serial.print("Emergency ");
  Serial.print("Machine is faulty ");
  Serial.print("Attend soon");
  delay(100);
  Serial.println((char)26);
  delay(3000);
   
   
}

void get_gsm_vol() 
{
 
  Serial.println("AT+CMGD=1");    
  delay(1000);
  Serial.println("AT+CMGF=1");    
  delay(1000);  // Delay of 1 second
  Serial.println("AT+CMGS=\"+919686102495\"\r"); 
  delay(1000);
  Serial.print("Emergency ");
  Serial.print("Voltage is exceeding ");
  Serial.print("Attend soon");
  delay(100);
  Serial.println((char)26);
  delay(3000);
   
   
}

void get_gsm1_vol() 
{
 
  Serial.println("AT+CMGD=1");    
  delay(1000);
  Serial.println("AT+CMGF=1");    
  delay(1000);  // Delay of 1 second
  Serial.println("AT+CMGS=\"+919606174917\"\r"); 
  delay(1000);
  Serial.print("Emergency ");
  Serial.print("Voltage is exceeding ");
  Serial.print("Attend soon");
  delay(100);
  Serial.println((char)26);
  delay(3000);
   
   
}