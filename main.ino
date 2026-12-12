#include <Servo.h>

// ===== PIN LAMPU (2, 3, 4) =====
const int lampuMerah  = 2;
const int lampuKuning = 3;
const int lampuHijau  = 4;

// ===== PIN SERVO (5, 7, 6) =====
const int pinServo1 = 5;   // Palang 1
const int pinServo2 = 7;   // Jembatan
const int pinServo3 = 6;   // Palang 2

Servo servo1;
Servo servo2;
Servo servo3;

// ===== PIN BUZZER (8) =====
const int buzzer = 8;

// ===== PIN SENSOR ULTRASONIK (Echo 9, Trig 10) =====
const int echoPin = 9;
const int trigPin = 10;

// ===== POSISI SERVO =====
int posPalang = 90;        // Awalnya TERBUKA (90 derajat)
int posJembatan = 0;       // Awalnya DATAR (0 derajat)

const int batasJarak = 15;

// ===== PENGATURAN BUZZER (MENGGUNAKAN HARDWARE TONE) =====
bool bunyiAktif = false;
unsigned long tMulaiBunyi = 0;
int freqSebelumnya = -1;

void mulaiBunyi() {
  bunyiAktif = true;
  tMulaiBunyi = millis();
  freqSebelumnya = -1;
}

void stopBunyi() {
  bunyiAktif = false;
  freqSebelumnya = -1;
  noTone(buzzer);
}

// Pola bel bersih: ding (880Hz) - jeda - dong (659Hz) - jeda, total 800ms
void updateBuzzer() {
  if (!bunyiAktif) return;

  unsigned long t = (millis() - tMulaiBunyi) % 800;
  int freqBaru = 0;

  if (t < 250)       freqBaru = 880;
  else if (t < 400)  freqBaru = 0;
  else if (t < 650)  freqBaru = 659;
  else               freqBaru = 0;

  if (freqBaru != freqSebelumnya) {
    if (freqBaru > 0) tone(buzzer, freqBaru);
    else noTone(buzzer);
    freqSebelumnya = freqBaru;
  }
}

void tunggu(unsigned long ms) {
  unsigned long mulai = millis();
  while (millis() - mulai < ms) {
    updateBuzzer();
  }
}

void nadaSelesai() {
  tone(buzzer, 523); delay(120);
  noTone(buzzer);    delay(30);
  tone(buzzer, 659); delay(120);
  noTone(buzzer);    delay(30);
  tone(buzzer, 784); delay(200);
  noTone(buzzer);
}

// ===== LAMPU =====
void lampu(int merah, int kuning, int hijau) {
  digitalWrite(lampuMerah, merah);
  digitalWrite(lampuKuning, kuning);
  digitalWrite(lampuHijau, hijau);
}

// ===== SENSOR =====
float bacaJarak() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long durasi = pulseIn(echoPin, HIGH, 30000);
  if (durasi == 0) return 999;

  return durasi * 0.0343 / 2;
}

// ===== KEDUA PALANG BERGERAK BERSAMAAN =====
void gerakPalang(int target) {
  int step = (target > posPalang) ? 1 : -1;
  while (posPalang != target) {
    posPalang += step;
    servo1.write(posPalang);
    servo3.write(180 - posPalang);
    tunggu(20);
  }
}

// ===== JEMBATAN BERGERAK =====
void gerakJembatan(int target) {
  int step = (target > posJembatan) ? 1 : -1;
  while (posJembatan != target) {
    posJembatan += step;
    servo2.write(posJembatan);
    tunggu(20);
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(lampuMerah, OUTPUT);
  pinMode(lampuKuning, OUTPUT);
  pinMode(lampuHijau, OUTPUT);
  pinMode(buzzer, OUTPUT);
  noTone(buzzer);

  // Servo palang: posisi awal TERBUKA (90)
  servo1.attach(pinServo1);
  servo3.attach(pinServo3);
  servo1.write(90);
  servo3.write(90);
  delay(1000);

  // Servo jembatan: posisi awal DATAR (0)
  servo2.attach(pinServo2);
  servo2.write(0);
  delay(1000);

  // Kondisi awal: lampu hijau
  lampu(0, 0, 1);
}

void loop() {
  float jarak = bacaJarak();

  Serial.print("Jarak: ");
  Serial.print(jarak);
  Serial.println(" cm");

  if (jarak <= batasJarak) {

    // 1. Lampu kuning + bel mulai
    lampu(0, 1, 0);
    mulaiBunyi();
    tunggu(1000);

    // 2. Kedua palang MENUTUP (90 -> 180)
    gerakPalang(180);
    tunggu(800);

    // 3. Lampu merah menyala
    lampu(1, 0, 0);

    // 4. Jembatan naik (0 -> 90)
    gerakJembatan(90);
    tunggu(3000);

    // 5. Jembatan turun (90 -> 0)
    gerakJembatan(0);
    tunggu(800);

    // 6. Lampu kuning menyala
    lampu(0, 1, 0);

    // 7. Kedua palang MEMBUKA kembali (180 -> 90)
    gerakPalang(90);
    tunggu(1000);

    // 8. Lampu hijau, bel berhenti, nada selesai
    lampu(0, 0, 1);
    stopBunyi();
    nadaSelesai();

    //
Tunggu objek menjauh
    while (bacaJarak() <= batasJarak) {
      delay(200);
    }
    delay(500);
  }
}
