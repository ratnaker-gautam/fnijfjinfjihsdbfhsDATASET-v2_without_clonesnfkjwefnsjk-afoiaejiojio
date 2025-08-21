//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Random number generator seed
unsigned int seed;

// Temperature sensor data
struct sensor_data {
  float temperature;
  time_t timestamp;
};

// Array to store sensor data
struct sensor_data data[100];

// Initialize the random number generator
void init_rng() {
  seed = time(NULL);
  srand(seed);
}

// Generate random temperature data
void generate_data() {
  for (int i = 0; i < 100; i++) {
    data[i].temperature = rand() % 100;
    data[i].timestamp = time(NULL);
  }
}

// Display the temperature data
void display_data() {
  printf("Temperature Data:\n");
  for (int i = 0; i < 100; i++) {
    printf("Timestamp: %s", ctime(&data[i].timestamp));
    printf("Temperature: %.2f\n", data[i].temperature);
  }
}

// Main program
int main() {
  // Initialize the random number generator
  init_rng();

  // Generate random temperature data
  generate_data();

  // Display the temperature data
  display_data();

  return 0;
}