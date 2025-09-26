unsigned long lastMillis = 0;
const unsigned long tempo = 5000;
unsigned long lastMillisDistance = 0;

unsigned long lastMillis1 = 0;
const unsigned long tempo1 = 100;
char letra = 0;

const int o1 = 25;
const int o2 = 33;
const int DAC = 26;
int saidaDAC = 0;

int estado = 1;

//Sensor Distancia
int d1 = 22;
int d2 = 23;

//Sensor Umidade
int u = 21;

void setup() {
  pinMode(o1, OUTPUT);
  pinMode(o2, OUTPUT);
  pinMode(DAC, OUTPUT);
  //Distancia
  pinMode(d1, INPUT);
  pinMode(d2, INPUT);
  digitalWrite(o1, LOW);
  digitalWrite(o2, LOW);
  Serial.begin(115200);
  //Umidade
  pinMode(u, INPUT);
}

void distancia(){
  int rD1 = digitalRead(d1);
  int rD2= digitalRead(d2);

    if(!rD1 && !rD2)
      Serial.println("sem obstaculo");
    else
      if(!rD1 && rD2)
        Serial.println("longe");
      else
        if(rD1 && !rD2)
          Serial.println("meia diatância");
        else
          Serial.println("perto");
}

void umidade(){
  int ru = digitalRead(u);
  if(ru)
    Serial.println("Umidade nao aceitavel");
  else
    Serial.println("Umidade aceitavel");
    
}
void loop() {
  if(millis() - lastMillisDistance > tempo){
    distancia();
    umidade();
    lastMillisDistance = millis();
  }
  letra = 0;
  
  if (Serial.available()) {
    letra = Serial.read();
    Serial.println(letra);
  }
	//Serial.println(estado);
  
  switch (estado) {
    case 1:
      digitalWrite(o1, LOW);
      digitalWrite(o2, LOW); 
    	saidaDAC = 255;
      dacWrite(DAC,saidaDAC);
      if (letra == 'a') {
        estado = 2;
        lastMillis = millis();
        digitalWrite(o1, LOW);
        digitalWrite(o2, HIGH);   // 01
        letra = 0;
      }
      break;

    case 2:

    	if(saidaDAC>0 && millis() - lastMillis1 > tempo1){
        saidaDAC -= 15;
        dacWrite(DAC,saidaDAC);
        lastMillis1 = millis();
      }
      
      if (letra == 'b' || millis() - lastMillis > tempo) {
        estado = 3;
        digitalWrite(o1, HIGH);
        digitalWrite(o2, LOW);    // 10
        lastMillis = millis();
        letra = 0;
      }
      break;

    case 3:
    	saidaDAC = 0;
      dacWrite(DAC,saidaDAC);
      if (millis() - lastMillis > tempo) {
        estado = 4;
        lastMillis = millis();
      }
      break;

    case 4:
    	if(saidaDAC<255 && millis() - lastMillis1 > tempo1){
        dacWrite(DAC,saidaDAC);
         saidaDAC += 15;
        Serial.println(saidaDAC);
        lastMillis1 = millis();
      }
      digitalWrite(o1, HIGH);
      digitalWrite(o2, HIGH);   // 11
    
      if (letra == 'a') {
        estado = 2;
        digitalWrite(o1, LOW);
        digitalWrite(o2, HIGH);   // 01
        lastMillis = millis();
        letra = 0;
      }
      if (millis() - lastMillis > tempo) {
        estado = 1;
        digitalWrite(o1, LOW);
        digitalWrite(o2, LOW);    // 00
        lastMillis = millis();
      }
      break;

    default:
      digitalWrite(o1, LOW);
      digitalWrite(o2, LOW);
      estado = 1;
      break;
  }
}