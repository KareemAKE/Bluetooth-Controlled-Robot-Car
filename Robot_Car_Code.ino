#include <SoftwareSerial.h>

// إعداد دبابيس البلوتوث (RX, TX)
SoftwareSerial BT(10, 11); 

// دبابيس التحكم في المواتير (L298N)
const int IN1 = 2;
const int IN2 = 3;
const int IN3 = 4;
const int IN4 = 5;

// دبابيس الإضافات
const int sirenPin = 12;      // السرينة (Piezo Buzzer)
const int laserPin = 13;      // الليزر أو الليد الفلاشر
const int headlightPin = A1;  // الكشاف الأمامي

char command;
bool sirenState = false;

void setup() {
  Serial.begin(9600);
  BT.begin(9600); // سرعة اتصال البلوتوث

  // تعريف دبابيس المواتير كـ Output
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // تعريف دبابيس الإضافات كـ Output
  pinMode(sirenPin, OUTPUT);
  pinMode(laserPin, OUTPUT);
  pinMode(headlightPin, OUTPUT);
}

void loop() {
  // استقبال الأوامر من الموبايل
  if (BT.available()) {
    command = BT.read();
    Serial.println(command);
    executeCommand(command);
  }

  // تشغيل السرينة بشكل مستمر لو حالتها True
  if (sirenState) {
    playSiren();
  }
}

// دالة تنفيذ الأوامر
void executeCommand(char cmd) {
  switch (cmd) {
    case 'F': forward(); break;       // قدام
    case 'B': backward(); break;      // ورا
    case 'L': left(); break;          // شمال
    case 'R': right(); break;         // يمين
    case 'S': stopCar(); break;       // توقف
    case 'X': drift(); break;         // دريفت
    case 'U': toggleLaser(); break;   // تشغيل/إيقاف الليزر
    case 'Y': toggleSiren(); break;   // تشغيل/إيقاف السرينة
    case 'H': toggleHeadlight(); break; // تشغيل/إيقاف الكشاف
  }
}

// --- دوال الحركة ---

void forward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void stopCar() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void drift() {
  // تشغيل مواتير جنب واحد عشان تعمل دريفت
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

// --- دوال الإضافات ---

void toggleLaser() {
  digitalWrite(laserPin, !digitalRead(laserPin)); // يعكس الحالة
}

void toggleHeadlight() {
  digitalWrite(headlightPin, !digitalRead(headlightPin)); // يعكس الحالة
}

void toggleSiren() {
  sirenState = !sirenState; // يعكس حالة السرينة
  if (!sirenState) {
    noTone(sirenPin); // يفصل الصوت لو الحالة بقت False
  }
}

void playSiren() {
  // تدرج التردد من 1000 هرتز لـ 4000 هرتز (صوت شرطة)
  for (int freq = 1000; freq <= 4000; freq += 20) {
    tone(sirenPin, freq);
    delay(5);
  }
  for (int freq = 4000; freq >= 1000; freq -= 20) {
    tone(sirenPin, freq);
    delay(5);
  }
}
