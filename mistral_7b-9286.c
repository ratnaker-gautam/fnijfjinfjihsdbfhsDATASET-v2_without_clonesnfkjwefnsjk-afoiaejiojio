//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <math.h>

#define THERMOMETER "/sys/class/thermometer/thermal_zone*/temp"
#define BUFFER_SIZE 32

int main(void) {
  int fd, i = 0;
  char buffer[BUFFER_SIZE];
  float temperature = 0;

  while (1) {
    fd = open(THERMOMETER, O_RDONLY);

    if (fd < 0) {
      perror("Can't open thermometer device");
      exit(EXIT_FAILURE);
    }

    if (read(fd, buffer, BUFFER_SIZE) < 0) {
      perror("Can't read thermometer device");
      exit(EXIT_FAILURE);
    }

    close(fd);

    temperature = atof(buffer);

    printf("\033[2J"); /* Clear the terminal screen */
    printf("\t-------------------------------------\n");
    printf("\t|           TEMPERATURE MONITOR       |\n");
    printf("\t-------------------------------------\n");
    printf("\t| Current Temperature: %.2f°C          |\n", temperature / 1000.0);
    printf("\t-------------------------------------\n");

    if (temperature > 45000) {
      printf("\t| Warning: High Temperature Detected! |\n");
      printf("\t-------------------------------------\n");
      printf("Sherlock: The room temperature is rising!\n");
      printf("221B Baker Street,\n");
      printf("London, NW1 6XE\n");
      printf("Phone: 020 7224 3242\n");
      printf("\n");
      sleep(5); /* Wait for 5 seconds */
    } else {
      printf("\t| Temperature within normal range.  |\n");
      printf("\t-------------------------------------\n\n");
    }

    i++;

    if (i % 10 == 0) { /* Update the temperature every 10 seconds */
      printf("Sherlock: The temperature is being monitored...\n");
      sleep(1);
    }
  }

  return EXIT_SUCCESS;
}