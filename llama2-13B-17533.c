//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DAY_LENGTH 86400  // 24 hours in seconds
#define WX_MAX 10        // maximum weather conditions
#define WX_MIN -10       // minimum weather conditions

// global variables
int current_weather = WX_MIN;  // current weather condition
int weather_forecast[7];      // weather forecast for next 7 days
int current_day = 0;          // current day of the week (0-6)

void set_weather(int day);        // set weather for a specific day
void display_weather();          // display current and forecasted weather

int main() {
  srand(time(NULL));           // initialize random number generator

  // set weather for the first day
  set_weather(0);

  // display current and forecasted weather
  display_weather();

  while (1) {
    // sleep for one day
    sleep(DAY_LENGTH);

    // update weather forecast for the next day
    set_weather(current_day + 1);

    // display current and forecasted weather
    display_weather();
  }

  return 0;
}

void set_weather(int day) {
  // generate random weather condition for the day
  int weather = rand() % WX_MAX + WX_MIN;

  // store weather condition for the day
  weather_forecast[day] = weather;
}

void display_weather() {
  printf("Current Weather: %d\n", current_weather);
  printf("Forecast for Next 7 Days:\n");

  for (int i = 0; i < 7; i++) {
    printf("Day %d: %d\n", i + 1, weather_forecast[i]);
  }
}