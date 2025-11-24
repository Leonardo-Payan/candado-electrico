#include <Servo.h>

Servo puerta;
//ATENCIÓN LEO - ATENCIÓN LEO - ATENCIÓN LEO
int clkPin = 2;//recuerda que EL RELOJ SALE EN EL DOS!!! 
int resetPin = 3;//EL RESETEO EN EL 3

int qPin = 8; //validador entra por el8  

int servoPin = 9; //el servo escucha al pin 8 y se activa con el pin 9

void setup() {
  Serial.begin(9600);

  pinMode(clkPin, OUTPUT);
  pinMode(resetPin, OUTPUT);
  pinMode(qPin, INPUT); 
  puerta.attach(servoPin);

  digitalWrite(clkPin, LOW);
  digitalWrite(resetPin, HIGH);

  puerta.write(0);
  Serial.println("");
  Serial.println("Papus Malvados y Asociados Corp.");
  delay(2000);
  Serial.println("Ingrese la contraseña:");
}

void loop() {
  int estadoQ = digitalRead(qPin);
  if (estadoQ == HIGH) {
    puerta.write(180);  
  } else {
    puerta.write(0);    
  }

  if (Serial.available() > 0) {

    String binStr = Serial.readStringUntil('\n');
    binStr.trim();

    for (int i = 0; i < binStr.length(); i++) {
      if (binStr[i] != '0' && binStr[i] != '1') {
        Serial.println("Creo que eso no es binario");
        return;
      }
    }

    int pulsos = 0;
    for (int i = 0; i < binStr.length(); i++) {
      pulsos = pulsos * 2 + (binStr[i] - '0');
    }

    Serial.print("Contrasña = ");
    Serial.print(binStr);
    Serial.print(" (");
    Serial.print(pulsos);
    Serial.println(" pulsos)");

    resetFlipFlops();

    delay(100);
    Serial.println("Mandando pulsos...");
    for (int i = 0; i < pulsos; i++) {
      clockPulse();
      delay(200);
    }

    Serial.println("Incorrecto. Ingresa otra contraseña:");
  }
}

void clockPulse() {
  digitalWrite(clkPin, HIGH);
  delayMicroseconds(50);
  digitalWrite(clkPin, LOW);
  delayMicroseconds(50);
}

void resetFlipFlops() {
  digitalWrite(resetPin, LOW);
  delay(20);
  digitalWrite(resetPin, HIGH);
}
