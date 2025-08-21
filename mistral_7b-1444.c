//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SKY_COLOR_CLEAR   "\033[1;5;30m"
#define SKY_COLOR_SUNNY   "\033[1;31m"
#define SKY_COLOR_RAINY   "\033[1;34m"
#define SKY_COLOR_THUNDER "\033[1;35m"
#define SKY_COLOR_NIGHT   "\033[1;37m"

#define TEMP_MIN -10
#define TEMP_MAX 30

typedef enum Weather { SUNNY, RAIN, THUNDER, NIGHT } Weather;

void print_sky(Weather weather) {
  switch (weather) {
    case SUNNY:
      printf("%s%s\n", SKY_COLOR_SUNNY, "*sun*");
      break;
    case RAIN:
      printf("%s%s\n", SKY_COLOR_RAINY, "*rain*");
      break;
    case THUNDER:
      printf("%s%s\n", SKY_COLOR_THUNDER, "*thunder*");
      break;
    case NIGHT:
      printf("%s%s\n", SKY_COLOR_NIGHT, "*stars*");
      break;
    default:
      printf("%s%s\n", SKY_COLOR_CLEAR, "*unknown*");
  }
}

int main() {
  srand(time(NULL));
  int temp = rand() % (TEMP_MAX - TEMP_MIN + 1) + TEMP_MIN;
  Weather weather;

  printf("------------------------------------\n");
  printf("|  Welcome to the Weather World!   |\n");
  printf("------------------------------------\n");

  // Simulate weather conditions
  for (int i = 0; i < 5; i++) {
    weather = (Weather)(rand() % 4);
    print_sky(weather);
    printf("| Temperature: %d°C |\n", temp);
    printf("------------------------------------\n");

    // Change temperature based on weather conditions
    switch (weather) {
      case SUNNY:
        temp += rand() % 5 + 1;
        break;
      case RAIN:
        temp -= rand() % 5;
        break;
      case THUNDER:
        temp += rand() % 10 + 5;
        break;
      case NIGHT:
        temp -= rand() % 10;
        break;
      default:
        break;
    }
  }

  printf("------------------------------------\n");
  printf("|  Have a nice day!                |\n");
  printf("------------------------------------\n");

  return 0;
}