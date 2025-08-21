//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: minimalist
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

//Define enum for weather types
typedef enum {SUNNY, CLOUDY, RAINY, SNOWY} weather_t;

//Define struct for weather data
typedef struct {
  weather_t type;
  int temp;
  int humidity;
  int windspeed;
} weather_data;

//Generate random weather data
weather_data generate_weather() {
  weather_data data;
  data.type = rand() % 4;
  data.temp = rand() % 30;
  data.humidity = rand() % 100;
  data.windspeed = rand() % 10;
  return data;
}

//Print weather data
void print_weather(weather_data data) {
  switch (data.type) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy.\n");
      break;
    case RAINY:
      printf("The weather is rainy.\n");
      break;
    case SNOWY:
      printf("The weather is snowy.\n");
      break;
  }
  printf("The temperature is %d degrees.\n", data.temp);
  printf("The humidity is %d%%.\n", data.humidity);
  printf("The windspeed is %d mph.\n", data.windspeed);
}

//Main function
int main() {
  //Seed random number generator
  srand(time(NULL));

  //Generate weather data
  weather_data data = generate_weather();

  //Print weather data
  print_weather(data);

  return 0;
}