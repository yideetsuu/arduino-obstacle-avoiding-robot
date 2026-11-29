#define trigPin 7 // hcsr04 trig pin
#define echoPin 8  // hcsr04 echo pin
#define motorEnable 6 // 1. motor pin
#define motorEnable2 5 // 2. motor pin
#define motor1A A1  // Motor 1 yön kontrol pini
#define motor1B A3  // Motor 1 ikinci yön kontrol pini
#define motor2A A2  // Motor 2 yön kontrol pini
#define motor2B A0  // Motor 2 ikinci yön kontrol pini


long duration;
int distance;
int threshold = 5; // Engel mesafesi (cm olarak ayarlanabilir)
int motorSpeed = 200; // PWM duty cycle, 0-255 arası. 128 ile %50 duty elde edilir.
int motorSpeed2 = 200; // PWM duty cycle, 0-255 arası. 128 ile %50 duty elde edilir.

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(motorEnable, OUTPUT);
  pinMode(motorEnable2, OUTPUT);
  pinMode(motor1A, OUTPUT);
  pinMode(motor1B, OUTPUT);
  pinMode(motor2A, OUTPUT);
  pinMode(motor2B, OUTPUT);

  
  Serial.begin(9600); // Seri monitör başlatma
}

void loop() {
  // Mesafe ölçümü
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2; // Mesafe hesaplama

  Serial.print("Mesafe: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Engel tespiti ve hareket kontrolü
  if (distance < threshold) {
    
    // İlk olarak geri çekil
    analogWrite(motorEnable, motorSpeed); 
    analogWrite(motorEnable2, motorSpeed2);
    digitalWrite(motor1A, LOW);
    digitalWrite(motor1B, HIGH);
    digitalWrite(motor2A, LOW);
    digitalWrite(motor2B, HIGH);
    delay(400); // 400ms geri git


    // Motorları sağa döndürme hareketine ayarla
    analogWrite(motorEnable, motorSpeed); 
    analogWrite(motorEnable2, motorSpeed2);
    digitalWrite(motor1A, HIGH);
    digitalWrite(motor1B, LOW);
    digitalWrite(motor2A, LOW);
    digitalWrite(motor2B, HIGH);
    delay(100); // 100ms sağa dön
    
  } else {
    // Engel yok, ileri hareket
    analogWrite(motorEnable, motorSpeed); 
    analogWrite(motorEnable2, motorSpeed2);
    digitalWrite(motor1A, HIGH);
    digitalWrite(motor1B, LOW);
    digitalWrite(motor2A, HIGH);
    digitalWrite(motor2B, LOW);
  }
  delay(100); // Ölçüm sıklığı
}
