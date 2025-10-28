#include <ESP8266WiFi.h>
#include <WiFiClient.h> 
#include <ESP8266WebServer.h>
#include <ESP8266HTTPClient.h>

#define ONE_SECOND            1000
#define ONE_MINUTE            60 * ONE_SEC
#define ONE_HOUR              60 * ONE_MINUTE

#define BAUD_RATE             115200
#define LED                   2
#define LED_ON                digitalWrite(LED,LOW);
#define LED_OFF               digitalWrite(LED,HIGH);

#define ACCESSS_POINT_MODE    true
#define STATION_MODE          false
#define HTTP_SUCESSFUL        200

#define SENDING_SUCESSFULL    true
#define SENDING_FAIL          false

#define SENDING_RETRY         3

#define CHAR_TIMEOUT          1
#define TOTAL_TIMEOUT         2

#define CONNECTED_TO_NW       true
#define NOT_CONNECTED_TO_NW   false

#define WIFI_CONNECT_TIMEOUT  ONE_SECOND * 30

const char* connectSsid              = "vivo 1804";
const char* connectPassword          = "rakshu21";

const char* ssid = connectSsid;
const char* password = connectPassword;

unsigned long myChannelNumber = 2413049,currentTime;
const char * myWriteAPIKey = "B02F8OYX4RO7ZZUE";
const char* server = "api.thingspeak.com";

char fd1[10]="0";
char fd2[10]="0";
char fd3[10]="0";



bool wifiMode = STATION_MODE;
bool ledState = false;

unsigned long statuscheckTimer = 0;
char buffer1[200]={0};
void setup() { 
  Serial.begin(BAUD_RATE);
  Serial.println("SYSTEM STARTED");
  delay(1000);
  pinMode(LED     ,    OUTPUT);

  if(coonectToNetwork() == CONNECTED_TO_NW) {
      Serial.println("\r\nSTATION MODE\r\n");
      wifiMode = STATION_MODE;
  }
}

void loop()
{
  if (Serial.available()) {
      recivedata(buffer1,100);
      Serial.print("rc: ");
      Serial.println(buffer1);
      phraseSerialdata(buffer1); 
   } 
  Serial.println("point1");
  sendDataToCloud();
  delay(5000);
}

void sendDataToCloud () {
    WiFiClient client;
    
    HTTPClient http;

    char buff[200]={0};
    char url[100] = "http://api.thingspeak.com/update?api_key=B02F8OYX4RO7ZZUE";
    sprintf(buff,"%s&field1=%s&field2=%s&field3=%s",url,fd1,fd2,fd3);
    Serial.println(buff);
    Serial.print("[HTTP] begin...\n");
    if (http.begin(client, buff)) 
    {  
      Serial.print("[HTTP] GET...\n");
      int httpCode = http.GET();
      if (httpCode > 0) {
        Serial.printf("[HTTP] GET... code: %d\n", httpCode);
        if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_MOVED_PERMANENTLY) {
          String payload = http.getString();
          Serial.println(payload);
        }
      } 
      else {
        Serial.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
      }
      http.end();
    } 
    else {
      Serial.println("[HTTP] Unable to connect");
    }
}
bool coonectToNetwork(){

  Serial.begin(115200);
  Serial.println();
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED,ledState);
    ledState=!ledState;
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());


  
    LED_ON;
    Serial.println("");
    Serial.print("CONNECTED           : ");
    Serial.println(connectSsid);
    Serial.print("IP ADDRESS          : ");
    Serial.println(WiFi.localIP());  //IP address assigned to your ESP
    return CONNECTED_TO_NW; 
}


void recivedata(char  *buffer1,int count){
  int i = 0;
  unsigned long timerStart, prevChar;
  timerStart = millis();
  prevChar = 0;
   Serial.println("inside recieve data");
  while(1){
    while (Serial.available()) {
            char c = Serial.read();
            prevChar = millis();
            buffer1[i++] = c;
            if(i >= count)break;
        }
        if(i >= count)break;
        if ((unsigned long) (millis() - timerStart) > TOTAL_TIMEOUT * 1000UL) {
            break;
        }
        //If interchar Timeout => return FALSE. So we can return sooner from this function. Not DO it if we dont recieve at least one char (prevChar <> 0)
        if (((unsigned long) (millis() - prevChar) > CHAR_TIMEOUT * 1000UL) && (prevChar != 0)) {
            break;
        }
    }
  buffer1[i]='\0';  
}

bool phraseSerialdata(char  *buffer1) {
  char *st=NULL,*en=NULL,*te=NULL,*ed=NULL;
  unsigned int i=0;
  
  if((NULL != ( st = strstr(buffer1,"start"))) && (NULL != ( en = strstr(buffer1,"end")))){
  
      if(NULL !=(te = strstr(st,"fd1:"))){
        if(NULL !=(ed = strstr(te,"*"))){
          te = te + 4;
         memset(fd1,'\0',sizeof(fd1));
          i=0;
          while(te != ed){
            fd1[i++] = *(te++);
          }
          fd1[i]='\0';
           Serial.print("fd1 : ");
           Serial.println(fd1);
        }
      }
      else{
         Serial.println("fd1 error");
        return false;
      }
      
      if(NULL !=(te = strstr(st,"fd2:"))){
        if(NULL !=(ed = strstr(te,"*"))){
          te = te + 4;
         memset(fd2,'\0',sizeof(fd2));
          i=0;
          while(te != ed){
            fd2[i++] = *(te++);
          }
          fd2[i]='\0';
           Serial.print("fd2 : ");
           Serial.println(fd2);
        }
      }
      else{
         Serial.println("fd2 error");
        return false;
      }

      if(NULL !=(te = strstr(st,"fd3:"))){
        if(NULL !=(ed = strstr(te,"*"))){
          te = te + 4;
         memset(fd3,'\0',sizeof(fd3));
          i=0;
          while(te != ed){
            fd3[i++] = *(te++);
          }
          fd3[i]='\0';
           Serial.print("fd3 : ");
           Serial.println(fd3);
        }
      }
      else{
         Serial.println("fd3 error");
        return false;
      }
  
   return true;
  }
  else{
     Serial.println("in  false");
    return false;
  }
}