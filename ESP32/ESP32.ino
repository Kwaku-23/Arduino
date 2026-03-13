// Define the pins for the ultrasonic sensor
int trigPin = 5;          // Trigger pin for ultrasonic sensor
int echoPin = 18;          // Echo pin for ultrasonic sensor
int buzzer = 26;        // Buzzer pin
int dt = 1500;          // Delay time between measurements
int containerLength = 20;  // Total height of the container in cm
float containerSize = 500; // Total capacity of the container in ml



void setup() {
  // Initialize the Serial Monitor
  Serial.begin(115200);
  
  // Set the trigPin as an OUTPUT and echoPin as an INPUT
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  // Clear the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(10);
  
  // Set the trigPin HIGH for 10 microseconds to send the pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Read the echoPin, which returns the sound wave travel time in microseconds
  long duration = pulseIn(echoPin, HIGH);
  
  // Calculate the distance
 float distance = duration * 0.0343 / 2;

//   // Calculate the height of the liquid in the container
  float liquidHeight = containerLength - distance;
//
//  // Calculate the amount of liquid left in the container
  float amountLeft = (liquidHeight / containerLength) * containerSize;
//  
  // Print the results to the Serial Monitor
  Serial.print("Distance to liquid surface: ");
  Serial.print(distance);
  Serial.println(" cm");

  Serial.print("Liquid height: ");
  Serial.print(liquidHeight);
  Serial.println(" cm");

  Serial.print("Amount of liquid left: ");
  Serial.print(amountLeft);
  Serial.println(" ml");

    // Check if the liquid level is low and trigger the buzzer
  if (liquidHeight < 5) {  // Adjust the threshold as needed
    digitalWrite(buzzer, HIGH); // Turn on the buzzer
    Serial.println("Warning: Low liquid level!");
  } else {
    digitalWrite(buzzer, LOW); // Turn off the buzzer
  }
  
  // Wait for a short period before the next measurement
  delay(dt);
}
