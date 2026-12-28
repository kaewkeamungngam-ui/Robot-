// หุ่นยนต์หลบสิ่งกีดขวาง
// อุปกรณ์: Arduino Uno, HC-SR04, L298N, มอเตอร์ DC 2 ตัว

const int TRIG = 9, ECHO = 10;
const int IN1 = 2, IN2 = 3, IN3 = 4, IN4 = 5;
const int SAFE_CM = 20;   // ระยะปลอดภัย (ซม.)

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  for (int pin = IN1; pin <= IN4; pin++) pinMode(pin, OUTPUT);
  Serial.begin(9600);
}

// วัดระยะด้วยคลื่นอัลตราโซนิก
long readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 30000);
  if (duration == 0) return 400;   // ไม่มีเสียงสะท้อน ถือว่าทางโล่ง
  return duration / 58;
}

// ควบคุมล้อซ้ายและขวา
void drive(bool a, bool b, bool c, bool d) {
  digitalWrite(IN1, a);
  digitalWrite(IN2, b);
  digitalWrite(IN3, c);
  digitalWrite(IN4, d);
}

void forward()   { drive(HIGH, LOW, HIGH, LOW); }
void backward()  { drive(LOW, HIGH, LOW, HIGH); }
void turnRight() { drive(HIGH, LOW, LOW, HIGH); }
void stopMotor() { drive(LOW, LOW, LOW, LOW); }

void loop() {
  long distance = readDistance();
  Serial.println(distance);

  if (distance > SAFE_CM) {
    forward();
  } else {
    stopMotor();   delay(200);
    backward();    delay(400);
    turnRight();   delay(350);
    stopMotor();   delay(200);
  }
  delay(50);
}
