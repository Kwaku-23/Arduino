/*************************************************************

  This example shows how value can be pushed from Arduino to
  the Blynk App.

  NOTE:
  BlynkTimer provides SimpleTimer functionality:
    http://playground.arduino.cc/Code/SimpleTimer

  App dashboard setup:
    Value Display widget attached to Virtual Pin V0, V1, V2
 *************************************************************/

/* Fill-in information from Blynk Device Info here */
#define BLYNK_TEMPLATE_ID           "TMPL219osraG5"
#define BLYNK_TEMPLATE_NAME         "LOCCKS"
#define BLYNK_AUTH_TOKEN            "RBdTIqrKFznSq2KAzdbSkbuW4oP2Diq7"

/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "Infinix HOT 40i";
char pass[] = "12345678";

// Define the pins for the ultrasonic sensor
int trigPin = 5;          // Trigger pin for ultrasonic sensor
int echoPin = 18;         // Echo pin for ultrasonic sensor
int buzzer = 26;          // Buzzer pin
int dt = 1500;            // Delay time between measurements
int containerLength = 20; // Total height of the container in cm
float containerSize = 500; // Total capacity of the container in ml
float threshold = 5;      // Threshold for low liquid level (in cm)

BlynkTimer timer;

// This function sends ultrasonic sensor readings to Blynk
void sendSensorData()
{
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

  // Calculate the height of the liquid in the container
  float liquidHeight = containerLength - distance;

  // Calculate the amount of liquid left in the container
  float amountLeft = (liquidHeight / containerLength) * containerSize;
  
  // Send the data to Blynk
  Blynk.virtualWrite(V0, distance);          // Send distance to V0
  Blynk.virtualWrite(V1, liquidHeight);      // Send liquid height to V1
  Blynk.virtualWrite(V2, amountLeft);        // Send amount left to V2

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

  // Check if the liquid level is below the threshold and trigger the buzzer
  if (liquidHeight < threshold) {  // Beep if liquid level is low
    digitalWrite(buzzer, HIGH); // Turn on the buzzer
    Serial.println("Warning: Low liquid level!");
  } else {
    digitalWrite(buzzer, LOW); // Turn off the buzzer
  }
}

void setup()
{
  // Debug console
  Serial.begin(115200);

  // Initialize the ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);

  // Initialize Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  // You can also specify server:
  //Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blynk.cloud", 80);
  //Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, IPAddress(192,168,1,100), 8080);

  // Setup a function to be called every second
  timer.setInterval(1000L, sendSensorData);
}

void loop()
{
  Blynk.run();
  timer.run(); // Initiates BlynkTimer
}
