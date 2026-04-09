// PINES
const int potPin = 34;
const int btnOnOff = 33;
const int btnDir = 26;

const int EN = 25;   // PWM
const int IN1 = 27;
const int IN2 = 14;

// CONFIGURAR PWM 
const int pwmFreq = 2500;
const int pwmResolution = 8; // 0-255

// VARIABLES
bool motorOn = false;
bool direccion = true;
int duty = 0;

bool lastBtnOnOff = HIGH;
bool lastBtnDir = HIGH;

// INCIALIZAR PINES Y LECTURA ADC Y PWM
void setup() {
  Serial.begin(115200);

  pinMode(btnOnOff, INPUT_PULLUP);
  pinMode(btnDir, INPUT_PULLUP);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // PWM CORE 3.X
  ledcAttach(EN, pwmFreq, pwmResolution);
}

// LECTURA ADC Y MAPEO 
void loop() {

  int raw = analogRead(potPin);
  duty = map(raw, 0, 4095, 0, 255);

  // BOTON 1 ON/OFF DETECTAR PULSACIÓN
  bool estadoBtn1 = digitalRead(btnOnOff);
  if (lastBtnOnOff == HIGH && estadoBtn1 == LOW) {
    motorOn = !motorOn; // CAMBIAR ESTADO DEL MOTOR
    delay(200);
  }
  lastBtnOnOff = estadoBtn1;  // ACTUALIZAR VARIABLES

  // BOTON 2 HORARIO/ANTIHORARIO DETECTAR PULSACIÓN
  bool estadoBtn2 = digitalRead(btnDir);
  if (lastBtnDir == HIGH && estadoBtn2 == LOW) {
    direccion = !direccion;    // CAMBIAR DIRECCIÓN
    delay(200);
  }
  lastBtnDir = estadoBtn2;  //ACTUALIZAR VARIABLES

  // MOTOR ENCENDIDO 
  if (motorOn) {
    ledcWrite(EN, duty);  //ENVIAR SEÑAL PWM

    if (direccion) {            // DIRECCIÓN DE MOTOR HORARIA
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
    } else {                    //DIRECCIÓN DE MOTOR ANTIHORARIA
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
    }

  } else {                     // SI ESTA APAGADO NO SEÑAL NI VOLTAJE 
    ledcWrite(EN, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  //IMPRESIÓN MONITOR SERIAL 
  Serial.print("Frecuencia PWM: ");
  Serial.print(pwmFreq);
  Serial.print(" Hz | Duty: ");
  Serial.print((duty / 255.0) * 100, 1);
  Serial.print(" % | Estado: ");
  Serial.print(motorOn ? "ON" : "OFF");
  Serial.print(" | Sentido: ");
  Serial.println(direccion ? "Horario" : "Antihorario");

  delay(200);
}