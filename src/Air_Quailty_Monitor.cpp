#include <Arduino.h>            // Include Arduino Library
#include <LiquidCrystal_I2C.h>  // Include LCD I2C Library
#include <Servo.h>              // Include Servo Library

// Set the LCD address to 0x27 for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo My_Servo;                      // create servo object to control a servo
int Position = 0;                    // variable to store the servo position

unsigned char Valve_Status = 0;      // 0 = Closed, 1 = Open

// define standard Air variable with 200 value
int standardAir = 200;

// Function Prototypes
void Open_Valve(void);   // Function to Open O2 Valve
void Close_Valve(void);  // Function to Close O2 Valve

// Commands inside void setup run once
void setup() {
  lcd.init();              // initialize the LCD with I2C protocol
  lcd.backlight();         // Turn on the LCD built-in backlight for better view
  pinMode(A0, INPUT);      // MQ135 is defined as an input

  pinMode(5, OUTPUT);      // Alarming LED is defined as an output

  My_Servo.attach(3);      // attaches the servo on pin 3 to the servo object
  My_Servo.write(0);       // tell servo to go to 0 degree at the beginning
  delay(15);
  Serial.begin(9600);
}

// Commands inside void loop run forever
void loop() {
  lcd.clear();  // Clear the LCD screen

  // Read the value of analog input from MQ135 and assign it in the variable sensorRead
  int sensorRead = analogRead(A0);

  // print "Sensor Reading: " to the serial monitor at the same line
  Serial.print("Sensor Reading: ");  // Display Sensor Reading label
  lcd.print("Air Quality:");         // Display Air Quality label
  // print The sensorRead value to the serial monitor at the same line
  Serial.print(sensorRead);
  lcd.print(sensorRead);

  // compare the sensor reading value with the standard fresh air value that we set in the code
  if (sensorRead > standardAir) {
    // print " ,Gas is detected" to the serial monitor at new line
    Serial.println(" ,Gas is detected");
    lcd.setCursor(0, 1);               // Move the cursor to column 0, line 1
    lcd.print("Smoke Detected");       // Display Smoke Detected message
    digitalWrite(5, HIGH);             // Turn on the alarming LED

    // Open O2 Valve if it's closed.
    if (Valve_Status == 0) {
      Open_Valve(); // Call the function to Open the O2 Valve
    }
  } else {
    // print " ,No gas detected" to the serial monitor at new line
    Serial.println(" ,No gas detected");
    lcd.setCursor(4, 1);               // Move the cursor to column 4, line 1
    lcd.print("No Smoke");             // Display No Smoke message
    digitalWrite(5, LOW);              // Turn off the alarming LED
    // Close O2 Valve if it's open.
    if (Valve_Status == 1) {
      Close_Valve(); // Call the function to Close the O2 Valve
    }
  }

  delay(200); // 200 ms in between readings
}

void Open_Valve(void) {
  Serial.println("\nOpening the O2 Valve...");
  // goes from 0 degrees to 180 degrees to open the O2 valve
  for (Position = 0; Position <= 180; Position++) {
    // in steps of 1 degree
    My_Servo.write(Position);  // tell servo to go to position in variable 'Position'
    delay(15);                 // waits 15ms for the servo to reach the position
  }
  Valve_Status = 1;  // Update the Valve status to be Open.
  Serial.println("\nO2 Valve. is Open!");
}

void Close_Valve(void) {
  Serial.println("\nClosing the O2 Valve...");
  // goes from 180 degrees to 0 degrees to close the O2 valve
  for (Position = 180; Position >= 0; Position--) {
    // in steps of 1 degree
    My_Servo.write(Position);  // tell servo to go to position in variable 'Position'
    delay(15);                 // waits 15ms for the servo to reach the position
  }
  Valve_Status = 0;  // Update the Valve status to be Closed.
  Serial.println("\nO2 Valve. is Closed!");
}
