// Front Sensor
const int trigFront = 22;
const int echoFront = 2;

// Left Sensor
const int trigLeft = 24;
const int echoLeft = 3;

// Right Sensor
const int trigRight = 26;
const int echoRight = 18;

long readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  return duration / 58;
}

void setup() {
  // Declare I/O
  pinMode(trigFront, OUTPUT);
  pinMode(echoFront, INPUT);

  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);

  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);

  Serial.begin(9600);

}

void loop() {
  
  long front = readDistanceCM(trigFront, echoFront);
  delay(50);

  long left = readDistanceCM(trigLeft, echoLeft);
  delay(50);

  long right = readDistanceCM(trigRight, echoRight);
  delay(50);

  Serial.print("Front: ");
  Serial.print(front);

  Serial.print(" cm  Left: ");
  Serial.print(left);

  Serial.print(" cm  Right: ");
  Serial.print(right);
  
  Serial.println(" cm");
}
