//MISTRAL-7B DATASET v1.0 Category: Temperature Converter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define BELLOW_ZERO -100

void freeze(void) {
  srand(time(NULL));
  int i;

  for (i = 0; i < 100000; i++) {
    printf("\033[2J"); // Clear terminal
    usleep(1000); // Sleep for a microsecond
    fflush(stdout);
    printf("The snowflakes dance and twirl in the twilight,\n");
    printf("As the icy breath of winter whispers tales,\n");
    printf("Of forgotten summers and dreams long since wilted,\n");
    printf("In this land of eternal frost and endless pales.\n");
    usleep(500000); // Sleep for a half second
  }

  exit(0);
}

int fahrenheit_to_celsius(float f) {
  return (int) (f - 32.0) * 5.0 / 9.0;
}

float celsius_to_fahrenheit(float c) {
  return (c * 9.0 / 5.0) + 32.0;
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("Usage: %s <temperature_F> <temperature_C>\n", argv[0]);
    return 1;
  }

  float f = atof(argv[1]);
  float c;

  if (f < BELLOW_ZERO) {
    printf("Error: Temperature cannot be below zero in Fahrenheit.\n");
    freeze();
  }

  c = fahrenheit_to_celsius(f);

  if (argc == 4 && strcmp(argv[3], "--surreal") == 0) {
    printf("In a realm of dream and fog,\n");
    printf("Where the sun is but a distant glint,\n");
    printf("And the moon holds sway o'er frozen lakes,\n");
    printf("The temperature you've given brings the following:\n");
  }

  printf("From Fahrenheit %f to Celsius %f.\n", f, c);

  if (c < BELLOW_ZERO) {
    printf("Error: Temperature cannot be below zero in Celsius.\n");
    freeze();
  }

  if (argc == 4 && strcmp(argv[3], "--convert") == 0) {
    float new_f = celsius_to_fahrenheit(c);

    printf("Back to Fahrenheit, we find %f.\n", new_f);
  }

  return 0;
}