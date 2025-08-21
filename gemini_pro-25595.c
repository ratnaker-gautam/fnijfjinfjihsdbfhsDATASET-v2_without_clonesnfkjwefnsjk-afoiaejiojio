//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Define the colors
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN "\033[0;36m"
#define WHITE "\033[0;37m"

//Define the temperature ranges
#define FREEZING 32
#define COLD 50
#define COMFORTABLE 70
#define WARM 85
#define HOT 95

//Get the current temperature
float get_temperature() {
  //Seed the random number generator
  srand(time(NULL));

  //Get a random temperature between -20 and 120 degrees Fahrenheit
  float temperature = (rand() % 140) - 20;

  return temperature;
}

//Display the temperature
void display_temperature(float temperature) {
  //Check the temperature range
  if (temperature < FREEZING) {
    printf(RED "%.1f degrees Fahrenheit - Brrr, it's freezing!\n", temperature);
  } else if (temperature < COLD) {
    printf(YELLOW "%.1f degrees Fahrenheit - It's a bit chilly.\n", temperature);
  } else if (temperature < COMFORTABLE) {
    printf(GREEN "%.1f degrees Fahrenheit - It's comfortable.\n", temperature);
  } else if (temperature < WARM) {
    printf(MAGENTA "%.1f degrees Fahrenheit - It's getting warm.\n", temperature);
  } else if (temperature < HOT) {
    printf(RED "%.1f degrees Fahrenheit - It's hot!\n", temperature);
  } else {
    printf(RED "%.1f degrees Fahrenheit - It's scorching!\n", temperature);
  }
}

int main() {
  //Get the current temperature
  float temperature = get_temperature();

  //Display the temperature
  display_temperature(temperature);

  return 0;
}