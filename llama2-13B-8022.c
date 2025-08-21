//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions and their probabilities
#define CLEAR 10
#define PARTLY_CLOUDY 20
#define CLOUDY 30
#define RAIN 40
#define THUNDERSTORM 50

// Define the weather simulation functions
void clear_weather(void);
void partly_cloudy_weather(void);
void cloudy_weather(void);
void rain_weather(void);
void thunderstorm_weather(void);

// Define the main weather simulation function
void weather_simulation(void) {
  int weather_condition = rand() % 100;

  // Recursively call the appropriate weather simulation function
  if (weather_condition < CLEAR) {
    clear_weather();
  } else if (weather_condition < PARTLY_CLOUDY) {
    partly_cloudy_weather();
  } else if (weather_condition < CLOUDY) {
    cloudy_weather();
  } else if (weather_condition < RAIN) {
    rain_weather();
  } else {
    thunderstorm_weather();
  }
}

// Define the clear weather function
void clear_weather(void) {
  printf("It's a beautiful, clear day!\n");
}

// Define the partly cloudy weather function
void partly_cloudy_weather(void) {
  printf("It's a partly cloudy day, with a few scattered clouds.\n");
}

// Define the cloudy weather function
void cloudy_weather(void) {
  printf("It's a cloudy day, with thick gray clouds covering the sky.\n");
}

// Define the rain weather function
void rain_weather(void) {
  printf("It's raining today, with a steady drizzle falling from the sky.\n");
}

// Define the thunderstorm weather function
void thunderstorm_weather(void) {
  printf("It's a thunderstorm today, with loud thunder and bright lightning flashing across the sky.\n");
}

int main(void) {
  srand(time(NULL)); // Seed the random number generator

  // Call the weather simulation function repeatedly
  for (int i = 0; i < 10; i++) {
    weather_simulation();
  }

  return 0;
}