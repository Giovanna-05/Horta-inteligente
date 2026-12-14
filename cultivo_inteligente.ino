#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Configurações do Sensor DHT11
#define DHTPIN 3
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Pinos dos Sensores Analógicos
const int pinoUmidade = A0;   // HL-69 (AO)
const int pinoLDR = A1;

// Pinos dos Atuadores
const int pinoBomba = 7;
const int pinoVentilador = 5;

// Inicialização do LCD I2C (Endereço 0x27, 16 colunas, 2 linhas)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);

  dht.begin();

  pinMode(pinoBomba, OUTPUT);
  pinMode(pinoVentilador, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Sistema Pronto");
  delay(2000);
  lcd.clear();
}

void loop() {
  // --- LEITURA E CALIBRAÇÃO DO SOLO (HL-69) ---
  int leituraSolo = analogRead(pinoUmidade);
  // 970 = seco | 720 = molhado
  int porcentagemSolo = map(leituraSolo, 970, 720, 0, 100);
  porcentagemSolo = constrain(porcentagemSolo, 0, 100);

  // --- LEITURA DO AR (DHT11) ---
  float temperaturaC = dht.readTemperature();
  float umidadeAr = dht.readHumidity();

  // Validação de leitura do sensor DHT11
  if (isnan(temperaturaC) || isnan(umidadeAr)) {
    Serial.println("Erro no DHT11");
    delay(2000);
    return;
  }

  // --- LEITURA DE LUMINOSIDADE (LDR) ---
  int valorLuz = analogRead(pinoLDR);

  // --- CONTROLE AUTOMÁTICO DA BOMBA ---
  if (porcentagemSolo < 60) {
    digitalWrite(pinoBomba, LOW);
  }
  else if (porcentagemSolo >= 80) {
    digitalWrite(pinoBomba, HIGH);
  }

  // --- CONTROLE AUTOMÁTICO DO VENTILADOR ---
  if (temperaturaC > 25) {
    digitalWrite(pinoVentilador, HIGH);
  }
  else {
    digitalWrite(pinoVentilador, LOW);
  }

  // --- GERENCIAMENTO DE ALERTAS ---
  String alerta = "";

  // Alertas de Solo
  if (porcentagemSolo < 40) {
    alerta += "IRRIGAR";              // Crítico
  }
  else if (porcentagemSolo >= 40 && porcentagemSolo < 60) {
    alerta += "SOLO.BAIXO";           // Atenção
  }
  else if (porcentagemSolo > 80) {
    alerta += "SOLO.ENCHARCADO";      // Excesso de água
  }
  else {
    alerta += "SOLO.IDEAL";           // Ideal
  }

  // Alertas de Temperatura
  if (temperaturaC < 15) {
    alerta += "|TEMP.BAIXA";
  }
  else if (temperaturaC > 25) {
    alerta += "|TEMP.ALTA";
  }
  else {
    alerta += "|TEMP.IDEAL";
  }

  // Alertas de Luz
  if (valorLuz < 300) {
    alerta += "|POUCA.LUZ";
  }
  else if (valorLuz > 800) {
    alerta += "|MUITA.LUZ";
  }
  else {
    alerta += "|LUZ.IDEAL";
  }

  // --- INTERPRETAÇÃO DO ESTADO DOS MOTORES ---
  String bomba = digitalRead(pinoBomba) ? "OFF" : "ON";
  String ventilador = digitalRead(pinoVentilador) ? "ON" : "OFF";

  // --- EXIBIÇÃO NO LCD: TELA 1 (Solo e Luz) ---
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("U.solo:");
  lcd.print(porcentagemSolo);
  lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("Luz:");
  lcd.print(valorLuz);
  delay(3000);

  // --- EXIBIÇÃO NO LCD: TELA 2 (Clima e Status Geral) ---
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperaturaC, 1);
  lcd.print("C U.ar:");
  lcd.print((int)umidadeAr);
  lcd.print("%");
  lcd.setCursor(0, 1);

  // Validação de estado ideal do ambiente
  if (alerta.indexOf("IRRIGAR") == -1 &&
      alerta.indexOf("TEMP.ALTA") == -1 &&
      alerta.indexOf("TEMP.BAIXA") == -1 &&
      alerta.indexOf("POUCA.LUZ") == -1 &&
      alerta.indexOf("MUITA.LUZ") == -1 &&
      alerta.indexOf("SOLO.ENCHARCADO") == -1) {
    lcd.print("Ambiente Ideal");
  } else {
    lcd.print("Ver Dashboard");
  }
  delay(3000);

  // --- ENVIO DOS DADOS (JSON) VIA SERIAL PARA PYTHON ---
  Serial.print("{");
  Serial.print("\"temperatura\":");
  Serial.print(temperaturaC, 1);
  Serial.print(",\"umidadeSolo\":");
  Serial.print(porcentagemSolo);
  Serial.print(",\"luminosidade\":");
  Serial.print(valorLuz);
  Serial.print(",\"bomba\":\"");
  Serial.print(bomba);
  Serial.print("\",\"ventilador\":\"");
  Serial.print(ventilador);
  Serial.print("\",\"alerta\":\"");
  Serial.print(alerta);
  Serial.println("\"}");

  delay(2000);
}
