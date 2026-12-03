#include <Servo.h>
#include <DHT.h>

// ----------------------
// PINOS
// ----------------------
const int trigPin = 9;
const int echoPin = 10;

const int servoPin = 6;
const int ledPin = 3;

const int ldrPin = A0;

// DHT11
const int dhtPin = 4;
#define DHTTYPE DHT11

DHT dht(dhtPin, DHTTYPE);

// ----------------------
// CONFIGURAÇÕES
// ----------------------
const int distanciaAbrir = 15;   // cm
const int limiteEscuro = 900;

Servo cancela;

// ----------------------
// FUNÇÃO ULTRASSÔNICO
// ----------------------
float medirDistancia() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duracao = pulseIn(echoPin, HIGH);

  float distancia = duracao * 0.0343 / 2;

  return distancia;
}

// ----------------------
// SETUP
// ----------------------
void setup() {

  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(ledPin, OUTPUT);

  cancela.attach(servoPin);

  // Inicia DHT11
  dht.begin();

  // Cancela começa fechada
  cancela.write(0);

  digitalWrite(ledPin, LOW);

  Serial.println("Estacionamento iniciado!");
}

// ----------------------
// LOOP
// ----------------------
void loop() {

  float distancia = medirDistancia();
  int luminosidade = analogRead(ldrPin);

  float temperatura = dht.readTemperature();
  float umidade = dht.readHumidity();

  Serial.println("===== ESTACIONAMENTO =====");

  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  Serial.print("LDR: ");
  Serial.println(luminosidade);

  // DHT11
  if (isnan(temperatura) || isnan(umidade)) {
    Serial.println("DHT11: ERRO DE LEITURA");
  } else {
    Serial.print("Temperatura DHT11: ");
    Serial.print(temperatura);
    Serial.println(" C");

    Serial.print("Umidade DHT11: ");
    Serial.print(umidade);
    Serial.println(" %");
  }

  // Cancela
  if (distancia > 0 && distancia <= distanciaAbrir) {
    cancela.write(90);
    digitalWrite(ledPin, HIGH);

    Serial.println("Status: Veiculo detectado");
    Serial.println("Cancela: ABERTA");
  } else {
    cancela.write(0);
    digitalWrite(ledPin, LOW);

    Serial.println("Cancela: FECHADA");
  }

  // Luminosidade
  if (luminosidade < limiteEscuro) {
    Serial.println("Ambiente: ESCURO");
  } else {
    Serial.println("Ambiente: ILUMINADO");
  }

  Serial.println("==========================");
  Serial.println();

  delay(2000);
}