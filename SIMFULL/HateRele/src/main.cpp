#include <Arduino.h>
#define RELEACT 2 //ativa o rele
#define RELEORDER A0 //le a solicitação de ativação da esp 32

void setup() {
  // put your setup code here, to run once:
  pinMode(RELEACT, OUTPUT);
  pinMode(RELEORDER, INPUT);  
}

void loop() {
  if (analogRead(RELEORDER) > 500) { //se a leitura do pino de solicitação for maior que 500, ativa o rele} {
    digitalWrite(RELEACT, HIGH);
    delay(2500); //mantem o rele ativo por 2.5 segundos
    digitalWrite(RELEACT, LOW);}
}