//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

// Define the motor control pins
#define MOTOR_A_FORWARD 18
#define MOTOR_A_BACKWARD 23
#define MOTOR_A_ENABLE 24

#define MOTOR_B_FORWARD 17
#define MOTOR_B_BACKWARD 27
#define MOTOR_B_ENABLE 22

// Define the sensor pins
#define SENSOR_LEFT 2
#define SENSOR_RIGHT 3

// Define the LED pins
#define LED_RED 4
#define LED_YELLOW 5
#define LED_GREEN 6

// Define the function to initialize the GPIO pins
void initGPIO() {
  // Export the GPIO pins
  system("echo 18 > /sys/class/gpio/export");
  system("echo 23 > /sys/class/gpio/export");
  system("echo 24 > /sys/class/gpio/export");
  system("echo 17 > /sys/class/gpio/export");
  system("echo 27 > /sys/class/gpio/export");
  system("echo 22 > /sys/class/gpio/export");
  system("echo 2 > /sys/class/gpio/export");
  system("echo 3 > /sys/class/gpio/export");
  system("echo 4 > /sys/class/gpio/export");
  system("echo 5 > /sys/class/gpio/export");
  system("echo 6 > /sys/class/gpio/export");

  // Set the GPIO pins to output
  system("echo out > /sys/class/gpio/gpio18/direction");
  system("echo out > /sys/class/gpio/gpio23/direction");
  system("echo out > /sys/class/gpio/gpio24/direction");
  system("echo out > /sys/class/gpio/gpio17/direction");
  system("echo out > /sys/class/gpio/gpio27/direction");
  system("echo out > /sys/class/gpio/gpio22/direction");
  system("echo in > /sys/class/gpio/gpio2/direction");
  system("echo in > /sys/class/gpio/gpio3/direction");
  system("echo out > /sys/class/gpio/gpio4/direction");
  system("echo out > /sys/class/gpio/gpio5/direction");
  system("echo out > /sys/class/gpio/gpio6/direction");
}

// Define the function to set the motor speeds
void setMotorSpeeds(int leftSpeed, int rightSpeed) {
  // Set the motor A speed
  if (leftSpeed > 0) {
    system("echo 1 > /sys/class/gpio/gpio18/value");
    system("echo 0 > /sys/class/gpio/gpio23/value");
  } else if (leftSpeed < 0) {
    system("echo 0 > /sys/class/gpio/gpio18/value");
    system("echo 1 > /sys/class/gpio/gpio23/value");
  } else {
    system("echo 0 > /sys/class/gpio/gpio18/value");
    system("echo 0 > /sys/class/gpio/gpio23/value");
  }

  // Set the motor B speed
  if (rightSpeed > 0) {
    system("echo 1 > /sys/class/gpio/gpio17/value");
    system("echo 0 > /sys/class/gpio/gpio27/value");
  } else if (rightSpeed < 0) {
    system("echo 0 > /sys/class/gpio/gpio17/value");
    system("echo 1 > /sys/class/gpio/gpio27/value");
  } else {
    system("echo 0 > /sys/class/gpio/gpio17/value");
    system("echo 0 > /sys/class/gpio/gpio27/value");
  }

  // Set the motor A enable
  system("echo 1 > /sys/class/gpio/gpio24/value");

  // Set the motor B enable
  system("echo 1 > /sys/class/gpio/gpio22/value");
}

// Define the function to read the sensor values
int readSensors() {
  // Read the left sensor value
  int leftSensorValue = system("cat /sys/class/gpio/gpio2/value");

  // Read the right sensor value
  int rightSensorValue = system("cat /sys/class/gpio/gpio3/value");

  // Return the sensor values
  return leftSensorValue | rightSensorValue;
}

// Define the function to set the LED colors
void setLEDs(int red, int yellow, int green) {
  // Set the red LED
  if (red) {
    system("echo 1 > /sys/class/gpio/gpio4/value");
  } else {
    system("echo 0 > /sys/class/gpio/gpio4/value");
  }

  // Set the yellow LED
  if (yellow) {
    system("echo 1 > /sys/class/gpio/gpio5/value");
  } else {
    system("echo 0 > /sys/class/gpio/gpio5/value");
  }

  // Set the green LED
  if (green) {
    system("echo 1 > /sys/class/gpio/gpio6/value");
  } else {
    system("echo 0 > /sys/class/gpio/gpio6/value");
  }
}

// Define the main function
int main() {
  // Initialize the GPIO pins
  initGPIO();

  // Set the motor speeds to zero
  setMotorSpeeds(0, 0);

  // Set the LED colors to off
  setLEDs(0, 0, 0);

  // Main loop
  while (1) {
    // Read the sensor values
    int sensorValues = readSensors();

    // If the left sensor is triggered, turn left
    if (sensorValues & (1 << SENSOR_LEFT)) {
      setMotorSpeeds(-100, 100);
      setLEDs(1, 0, 0);
    }
    // If the right sensor is triggered, turn right
    else if (sensorValues & (1 << SENSOR_RIGHT)) {
      setMotorSpeeds(100, -100);
      setLEDs(0, 1, 0);
    }
    // Otherwise, go forward
    else {
      setMotorSpeeds(100, 100);
      setLEDs(0, 0, 1);
    }

    // Sleep for 100 milliseconds
    usleep(100000);
  }

  // Return 0
  return 0;
}