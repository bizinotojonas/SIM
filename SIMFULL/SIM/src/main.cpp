#include <arduino.h>
#include <LiquidCrystal_I2C.h>
#include<sMQTTBroker.h>
#include <WiFi.h>
//ip esp 10.204.35.87
//MQTT Broker

const char* ssid = "Jonas";
const char* password = "99843512jo";


//MQTT Receptor
void mqttreceive(const char* payload, uint32_t length);
class MyBroker : public sMQTTBroker {

public:

  bool onMessage(sMQTTEvent *event, const char* topic, const char* payload, uint32_t length) {

    Serial.print("Topico: ");
    Serial.println(topic);

    Serial.print("Payload: ");

    for(int i=0;i<length;i++){
      Serial.print((char)payload[i]);
    }
    Serial.println();

    // verificar tópico da bomba
    if(strcmp(topic,"pump/control") == 0)
    {
      mqttreceive(payload,length);
    }

    return true;
  }
};

MyBroker broker;

#define PUMP 14
#define UmiA 32
#define col 16
#define lin 2
#define ende 0x27

LiquidCrystal_I2C
lcd(ende,col,lin);

//declaração de funções
void pumpcontrolanalog();
void displaywrite();
void umiread();
void mqttsend();
void mqttreceive(const char* payload, uint32_t length);
void pumpcontrol();

float umidityanalog, refumi;
bool pumporder, pumporderbrowser;
int lastSend = 0;
void setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
  pinMode(UmiA, INPUT);
  pinMode(PUMP, OUTPUT);

  Serial.begin(9600);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  

  Serial.print("Conectando ao WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  broker.init(1883, false);
}

void loop() {
  broker.update();

  umiread();

  pumpcontrolanalog();

  pumpcontrol();

  displaywrite();

  if (millis() - lastSend > 5000)
  {
    mqttsend();
    lastSend = millis();
  }
}

// put function definitions here:

void displaywrite()
{
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Umidade: ");
  lcd.print(refumi);
  delay(3000);
}
void umiread()
{
  umidityanalog = analogRead(UmiA);
  refumi = map(umidityanalog,0,4095,0,1000)/10.0;
}
void pumpcontrol()
{
  digitalWrite (PUMP, pumporder || pumporderbrowser);
}


void pumpcontrolanalog()
{
  if (refumi < 40)
  {
    pumporder = HIGH;
  }
  else
  {
    pumporder = LOW;
  }
}
void mqttsend(){

  char msg[20];

  sprintf(msg,"%.2f",refumi);
  broker.publish("soil/umidity",msg);
  Serial.println("Dados enviados MQTT");
  Serial.print("MQTT enviado: ");
  Serial.println(refumi);
}

void mqttreceive(const char* payload, uint32_t length){
  //receive data from web
  if (length == 1)
  {
    if (payload[0] == '1')
    {
      pumporderbrowser = HIGH;
      pumpcontrol();
    }
    else if (payload[0] == '0')
    {
      pumporderbrowser = LOW;
    }
  }
}
