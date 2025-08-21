//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Constants for the weather options
#define SUNNY 1
#define CLOUDY 2
#define RAINING 3
#define SNOWING 4

//Function to generate a random weather option
int get_weather() {
  int weather_options[] = {SUNNY, CLOUDY, RAINING, SNOWING};
  return weather_options[rand() % 4];
}

//Function to print the weather for a given day
void print_weather(int weather) {
  switch (weather) {
    case SUNNY:
      printf("The day is sunny and bright!\n");
      break;
    case CLOUDY:
      printf("The day is cloudy and overcast.\n");
      break;
    case RAINING:
      printf("The day is rainy and wet.\n");
      break;
    case SNOWING:
      printf("The day is snowy and cold.\n");
      break;
  }
}

int main() {
  //Seed the random number generator
  srand(time(NULL));

  //Generate the weather for the next 7 days
  int weather_forecast[7];
  for (int i = 0; i < 7; i++) {
    weather_forecast[i] = get_weather();
  }

  //Print the weather forecast
  printf("The weather forecast for the next 7 days is:\n");
  for (int i = 0; i < 7; i++) {
    printf("Day %d: ", i + 1);
    print_weather(weather_forecast[i]);
  }

  return 0;
}