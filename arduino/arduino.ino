//Sensor de Temperatura e Umidade DHT 11
#include "DHT.h"
#define DHTTYPE DHT11 // DHT11
DHT dht(31, DHTTYPE);
int u = 38;

//Sensor de Distância
const int trigPin = 28;
const int echoPin = 24;
#define SOUND_SPEED 0.034
long duration;
float distanceCm;
int d1 = 36;
int d2 = 37;


int LED1 = 47;
int LED2 = 32;
int i1 = 51;
int i2 = 53;




bool estadoLED1 = 1 ;
bool estadoLED2 = 1 ;
unsigned long lastMillisLED1 = 0;
unsigned long lastMillisLED2 = 0;
unsigned long lastMillisDistance = 0;
int tempo = 1000;

void setup() {
  pinMode(i1,INPUT);
  pinMode(i2,INPUT);
	pinMode(LED1, OUTPUT);
	pinMode(LED2, OUTPUT);  
  Serial.begin(115200);
  dht.begin();//Sensor DH11

  //Sensor distancia
  pinMode(trigPin, OUTPUT);
  pinMode (echoPin, INPUT);
  pinMode(d1, OUTPUT);
	pinMode(d2, OUTPUT); 

  //Sensor umidade
  pinMode(u, OUTPUT);
}

int ESTADO = 1;

int estados(){
  int leituraI1 = digitalRead(i1);
  int leituraI2 = digitalRead(i2);
  if(!leituraI1 && !leituraI2)
    return 1;
  else
    if(!leituraI1 && leituraI2)
      return 2;
    else
      if(leituraI1 && !leituraI2)
        return 3;
      else
        return 4;
  
}




void idle(){
	digitalWrite(LED1, LOW);
	digitalWrite(LED2, LOW);
}


void cleaning(){

  if(millis() - lastMillisLED1 >  100){
    estadoLED1 = !estadoLED1;
    digitalWrite(LED1, estadoLED1);
    lastMillisLED1 = millis();
  }
  
	digitalWrite(LED2, LOW);
}


void docking(){
  	digitalWrite(LED1, LOW);
  
	if(millis() - lastMillisLED2 >  50){
    	estadoLED2 = !estadoLED2;
    	digitalWrite(LED2, estadoLED2);
    	lastMillisLED2 = millis();
    }
}


void charging(){
  if(millis() - lastMillisLED1 >  100){
    	estadoLED1 = !estadoLED1;
    	digitalWrite(LED1, estadoLED1);
    	lastMillisLED1 = millis();
    }

    if(millis() - lastMillisLED2 >  50){
    	estadoLED2 = !estadoLED2;
    	digitalWrite(LED2, estadoLED2);
      	lastMillisLED2 = millis();
    }
}

void umidade(){
  
  float humi = dht.readHumidity();
  Serial.print("Umidade: ");
  Serial.println(humi);

  if(humi > 75.00)
    digitalWrite(u, HIGH);
  else
    digitalWrite(u, LOW);

  
}

void distancia(){
  

   
     digitalWrite(trigPin, LOW);
  delayMicroseconds (2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds (10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distanceCm = duration * SOUND_SPEED/2;
  Serial.println(distanceCm);
  
  if(distanceCm <= 15.00){
    digitalWrite(d1, HIGH);
    digitalWrite(d2, HIGH);
  } else{
    if(distanceCm> 15.00 && distanceCm <= 30.00){
      digitalWrite(d1, HIGH);
    digitalWrite(d2, LOW);
    }
    else{ 
      if(distanceCm> 30.00 && distanceCm <= 70.00){
        digitalWrite(d1, LOW);
        digitalWrite(d2, HIGH);
      }
      else{
        digitalWrite(d1, LOW);
        digitalWrite(d2, LOW);
      }
    }
  }
  
}

void luminosidade(){

}
void loop() {
  ESTADO = estados();
  if(millis()- lastMillisDistance > tempo){
  umidade();
  distancia();
  
  lastMillisDistance = millis();
  }
  switch(ESTADO){
    case 1:
      idle();
      break;
    case 2:
      cleaning();
      break;
    
    case 3:
      docking();
      break;
    
    case 4:
      charging();
      break;
    
    default:
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
      break;
  }
}