#define BLYNK_TEMPLATE_ID "ISI_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Waste Bin"
#define BLYNK_AUTH_TOKEN "ISI_AUTH_TOKEN"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

char ssid[] = "NAMA_WIFI";
char pass[] = "PASSWORD_WIFI";

const int TRIG_PIN = 23, ECHO_PIN = 19, IR_PIN = 27;
const int SERVO_PIN = 18, MQ_PIN = 34;
const int LED_HIJAU_PIN = 26, LED_MERAH_PIN = 25, BUZZER_PIN = 32;

const float TINGGI_KOSONG = 15.1;
const float AMBANG_PENUH = 80.0;
const int AMBANG_GAS = 4096; // Sesuaikan setelah kalibrasi MQ-135.

const int SUDUT_TUTUP = 90, SUDUT_BUKA = 20;
const bool BUZZER_ACTIVE_LOW = true;

const unsigned long WAKTU_TUTUP = 3000;
const unsigned long INTERVAL_SENSOR = 500;
const unsigned long INTERVAL_SERIAL = 1000;
const unsigned long INTERVAL_BLYNK = 2000;

Servo servoTutup;
BlynkTimer timer;

unsigned long waktuIR = 0, waktuSensor = 0, waktuSerial = 0;
bool tutupTerbuka = false;
float kepenuhanTerakhir = 0;
int nilaiMQTerakhir = 0;

float bacaJarak() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long durasi = pulseIn(ECHO_PIN, HIGH, 30000);
  if (durasi == 0) return TINGGI_KOSONG;
  return durasi * 0.0343 / 2.0;
}

float bacaJarakRataRata() {
  float total = 0;
  for (int i = 0; i < 5; i++) {
    total += bacaJarak();
    delay(20);
  }
  return total / 5.0;
}

void prosesTutupOtomatis() {
  if (digitalRead(IR_PIN) == LOW) {
    waktuIR = millis();
    if (!tutupTerbuka) {
      servoTutup.write(SUDUT_BUKA);
      tutupTerbuka = true;
      Serial.println("IR mendeteksi objek -> Tutup DIBUKA");
    }
  }

  if (tutupTerbuka && millis() - waktuIR >= WAKTU_TUTUP) {
    servoTutup.write(SUDUT_TUTUP);
    tutupTerbuka = false;
    Serial.println("Waktu tunggu habis -> Tutup DITUTUP");
  }
}

void prosesSensor() {
  if (millis() - waktuSensor < INTERVAL_SENSOR) return;
  waktuSensor = millis();

  float jarak = bacaJarakRataRata();
  kepenuhanTerakhir = constrain(
    ((TINGGI_KOSONG - jarak) / TINGGI_KOSONG) * 100.0, 0.0, 100.0
  );
  nilaiMQTerakhir = analogRead(MQ_PIN);

  bool hampirPenuh = kepenuhanTerakhir >= AMBANG_PENUH;
  bool gasTinggi = nilaiMQTerakhir >= AMBANG_GAS;
  bool alarm = hampirPenuh || gasTinggi;

  digitalWrite(LED_HIJAU_PIN, hampirPenuh ? LOW : HIGH);
  digitalWrite(LED_MERAH_PIN, hampirPenuh ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, BUZZER_ACTIVE_LOW ? (alarm ? LOW : HIGH)
                                             : (alarm ? HIGH : LOW));

  if (millis() - waktuSerial >= INTERVAL_SERIAL) {
    waktuSerial = millis();
    Serial.printf(
      "Jarak: %.1f cm | Kepenuhan: %.0f%% | MQ-135: %d | LED: %s | Buzzer: %s\\n",
      jarak, kepenuhanTerakhir, nilaiMQTerakhir,
      hampirPenuh ? "MERAH (PENUH)" : "HIJAU (NORMAL)",
      alarm ? "ON" : "OFF"
    );
  }
}

void kirimDataBlynk() {
  if (!Blynk.connected()) return;
  Blynk.virtualWrite(V0, (int)kepenuhanTerakhir);
  Blynk.virtualWrite(V1, nilaiMQTerakhir);
  Serial.println("Data berhasil dikirim ke Blynk");
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IR_PIN, INPUT);
  pinMode(MQ_PIN, INPUT);
  pinMode(LED_HIJAU_PIN, OUTPUT);
  pinMode(LED_MERAH_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_HIJAU_PIN, HIGH);
  digitalWrite(LED_MERAH_PIN, LOW);
  digitalWrite(BUZZER_PIN, BUZZER_ACTIVE_LOW ? HIGH : LOW);

  servoTutup.setPeriodHertz(50);
  servoTutup.attach(SERVO_PIN, 500, 2500);
  servoTutup.write(SUDUT_TUTUP);

  Serial.println("Smart Waste Bin + Blynk");
  Serial.println("Menghubungkan ke Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(INTERVAL_BLYNK, kirimDataBlynk);
  Serial.println("Sistem Smart Waste Bin Siap!");
}

void loop() {
  Blynk.run();
  timer.run();
  prosesTutupOtomatis();
  prosesSensor();
}
