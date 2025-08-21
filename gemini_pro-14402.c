//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define CYAN "\x1b[36m"
#define RESET "\x1b[0m"

struct SensorData {
  float temperature;
  float humidity;
  float pressure;
};

void display(struct SensorData data) {
  printf(CYAN "** Ambient Environment Monitor **\n" RESET);
  printf("Temperature: %.2f °C\n", data.temperature);
  printf("Humidity: %.2f %%\n", data.humidity);
  printf("Pressure: %.2f mmHg\n", data.pressure);
}

void handle_signal(int signal) {
  printf(CYAN "\n** System Interrupted! **\n" RESET);
  exit(0);
}

int main() {
  // Initialize sensor data
  struct SensorData data = {
    .temperature = 20.0f,
    .humidity = 50.0f,
    .pressure = 1013.0f
  };

  // Signal handler for graceful shutdown
  signal(SIGINT, handle_signal);

  // Persistent loop to monitor temperature
  while (1) {
    // Simulate new data every 500ms
    usleep(500000);

    // Update temperature (random variation within ±1°C)
    data.temperature += ((rand() % 2000) - 1000) / 1000.0f;

    // Display updated data
    display(data);
  }

  return 0;
}