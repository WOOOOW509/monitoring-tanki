// Pin Sensor HC-SR04
const int trigPin = 9;
const int echoPin = 10;
const int buzzer = 8;

// Tinggi tangki dalam cm (sesuaikan dengan tangki Anda)
const int tinggiTangki = 100; 

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  long duration;
  int distance, percentage;

  // Baca Sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  // Hitung Persentase (Semakin dekat jarak, semakin penuh air)
  percentage = map(distance, 5, tinggiTangki, 100, 0);
  
  // Batasi persentase agar tetap di antara 0% - 100%
  if (percentage < 0) percentage = 0;
  if (percentage > 100) percentage = 100;

  // KIRIM DATA KE PYTHON lewat Serial Monitor
  Serial.println(percentage);

  // Logika Buzzer: Bunyi bip pendek jika air hampir habis (di bawah 15%)
  if (percentage < 15) {
    digitalWrite(buzzer, HIGH);
    delay(100);
    digitalWrite(buzzer, LOW);
  } else {
    digitalWrite(buzzer, LOW);
  }
  
  delay(1000); // Pembacaan setiap 1 detik
}