//Falcon2-11B DATASET v1.0 Category: Temperature monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // Open the /proc/acpi directory to read temperature sensor data
  int fd = open("/proc/acpi", O_RDONLY);
  if (fd == -1) {
    perror("Failed to open /proc/acpi");
    exit(1);
  }

  // Read the first line of the temperature sensor data
  char line[128];
  if (read(fd, line, sizeof(line)) == -1) {
    perror("Failed to read from /proc/acpi");
    exit(1);
  }

  // Close the /proc/acpi directory
  close(fd);

  // Parse the temperature sensor data
  char *sensor = strstr(line, "Temperature:");
  if (sensor == NULL) {
    perror("Failed to find temperature sensor data");
    exit(1);
  }

  // Extract the temperature value from the sensor data
  char *endptr;
  int temp = strtol(sensor + strlen("Temperature: "), &endptr, 10);
  if (endptr == sensor + strlen("Temperature: ") || *endptr!= '\0') {
    perror("Failed to extract temperature value");
    exit(1);
  }

  // Convert the temperature value to Celsius
  temp = (temp - 45) * 0.5;

  // Print the temperature value to the console
  printf("Temperature: %.2f degrees Celsius\n", temp);

  // Exit the program
  exit(0);
}