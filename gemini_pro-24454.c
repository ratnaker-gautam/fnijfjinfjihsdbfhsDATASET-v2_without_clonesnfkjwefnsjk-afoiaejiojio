//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Romeo and Juliet's love story
int main() {
  // Setting the stage
  int day = 1;
  int hour = 0;
  int year = 2023;

  // Introducing our star-crossed lovers
  char romeo[] = "Romeo";
  char juliet[] = "Juliet";

  // The weather, a fickle mistress
  char weather[50];
  int temperature;
  int humidity;

  // Seeding the random number generator for our weather simulation
  srand(time(NULL));

  // Our love story unfolds...
  while (day <= 365) {
    // Updating the time
    hour++;
    if (hour == 24) {
      hour = 0;
      day++;
    }

    // Setting the weather for the day
    if (rand() % 10 == 0) {
      strcpy(weather, "Sunny");
      temperature = (rand() % 20) + 10;
      humidity = (rand() % 50) + 30;
    } else if (rand() % 10 == 1) {
      strcpy(weather, "Rainy");
      temperature = (rand() % 10) + 5;
      humidity = (rand() % 50) + 50;
    } else {
      strcpy(weather, "Cloudy");
      temperature = (rand() % 15) + 5;
      humidity = (rand() % 40) + 40;
    }

    // Romeo and Juliet's day unfolds...
    printf("\nDay %d, Hour %d, Year %d\n", day, hour, year);
    printf("The weather: %s\n", weather);
    printf("The temperature: %d degrees Celsius\n", temperature);
    printf("The humidity: %d percent\n", humidity);

    // If it's night, they meet in secret
    if (hour >= 18 && hour <= 24) {
      printf("\nRomeo and Juliet meet in secret under the moonlight.\n");
    }
  }

  // As the year ends, their love endures
  printf("\nAs the year ends, Romeo and Juliet's love remains strong, despite the ups and downs of the weather.\n");
  printf("They have weathered many storms together, and their love has only grown stronger.\n");
  printf("And so, their love story continues, a timeless tale of two hearts united by fate.\n\n");

  return 0;
}