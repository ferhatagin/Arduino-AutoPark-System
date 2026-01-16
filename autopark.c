#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Pin tanımlamaları
const int trigPin1 = 2; // Giriş sensörü (servo motorun önünde)
const int echoPin1 = 3;
const int trigPin2 = 4; // Çıkış sensörü (servo motorun arkasında)
const int echoPin2 = 5;
const int irSensor1 = 6; // Hız ölçümü için 1. IR sensör
const int irSensor2 = 7; // Hız ölçümü için 2. IR sensör
const int servoPin = 9;  // Servo motor pin

// LCD ekran
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Servo motor
Servo servo;

// sensör değişkenkenleri ve tanımlamalar
long distance1 = 0, distance2 = 0;
int doluluk = 0;
const int maxDoluluk = 5;
unsigned long startTime = 0, endTime = 0;
float speed = 0.0;
const float sensorDistance = 0.1; // Sensörler arası mesafe (metre)
const int distanceThreshold = 25; // Ultrasonik sensör eşik mesafesi (cm)

void setup() {
  // Seri haberleşmeyi başlat
  Serial.begin(9600);

  // Pin modlarını ayarla
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(irSensor1, INPUT);
  pinMode(irSensor2, INPUT);

  // LCD ekranı başlatma ve arka plan kodu
  lcd.begin();
  lcd.backlight();

  // Servoyu kapalı halde baslat
  servo.attach(servoPin);
  servo.write(0); // Kapı başlangıçta kapalı

  // Ekranda başlangıç bilgilerini göster
  lcd.setCursor(0, 0);
  lcd.print("Doluluk: 0/5");
  lcd.setCursor(0, 1);
  lcd.print("Hiz: -- km/h");
}

void loop() {
  // Mesafe ölçümleri
  distance1 = measureDistance(trigPin1, echoPin1);
  distance2 = measureDistance(trigPin2, echoPin2);

  // Giriş işlemi
  if (distance1 < distanceThreshold && doluluk < maxDoluluk) {
    doluluk++;
    openGate();
    lcdDisplay();
  }

  // Çıkış işlemi
  if (distance2 < distanceThreshold && doluluk > 0) {
    doluluk--;
    openGate();
    lcdDisplay();
  }

  // Hız ölçümü
  if (digitalRead(irSensor1) == HIGH) {
    startTime = millis();
    while (digitalRead(irSensor2) == LOW); // İkinci sensör tetiklenmesini bekle
    endTime = millis();
    calculateSpeed();
  }

  delay(100); // Döngü gecikmesi
}

// Mesafe ölçüm fonksiyonu
long measureDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2;
}

// Kapıyı açıp kapama işlemi
void openGate() {
  servo.write(90); // Kapıyı aç
  delay(5000);
  servo.write(0); // Kapıyı kapat
  delay(5000);
}

// Hız hesaplama fonksiyonu
void calculateSpeed() {
  float timeElapsed = (endTime - startTime) / 1000.0; // Saniyeye çevir
  if (timeElapsed > 0) {
    speed = (sensorDistance / timeElapsed) * 3.6; // Hızı km/h olarak hesapla
    lcd.setCursor(0, 1);
    lcd.print("Hiz: ");
    lcd.print(speed, 2);
    lcd.print(" km/h    "); // Fazla karakterleri temizler
  }
}

// LCD ekranı güncelleme
void lcdDisplay() {
  lcd.setCursor(0, 0);
  lcd.print("Doluluk: ");
  lcd.print(doluluk);
  lcd.print("/");
  lcd.print(maxDoluluk);
  lcd.print("    "); // Fazla karakterleri temizler
}
