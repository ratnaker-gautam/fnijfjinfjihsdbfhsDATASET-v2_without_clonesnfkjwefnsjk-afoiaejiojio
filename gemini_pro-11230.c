//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare the suspects and their alibis.
char *suspects[] = { "Dr. Watson", "Sherlock Holmes", "Inspector Lestrade", "Mycroft Holmes", "Irene Adler" };
char *alibis[] = { "Was at the crime scene", "Was at 221B Baker Street", "Was at Scotland Yard", "Was at Diogenes Club", "Was at the opera" };

// Declare the weather conditions.
char *weather[] = { "Sunny", "Rainy", "Snowy", "Foggy", "Windy" };

// Declare the time of day.
char *timeOfDay[] = { "Morning", "Afternoon", "Evening", "Night" };

// Declare the function to generate a random alibi.
char *generateAlibi() {
  // Get a random index for the alibi array.
  int alibiIndex = rand() % 5;

  // Return the alibi at the random index.
  return alibis[alibiIndex];
}

// Declare the function to generate a random weather condition.
char *generateWeather() {
  // Get a random index for the weather array.
  int weatherIndex = rand() % 5;

  // Return the weather condition at the random index.
  return weather[weatherIndex];
}

// Declare the function to generate a random time of day.
char *generateTimeOfDay() {
  // Get a random index for the timeOfDay array.
  int timeOfDayIndex = rand() % 4;

  // Return the time of day at the random index.
  return timeOfDay[timeOfDayIndex];
}

// Declare the function to print the weather simulation.
void printWeatherSimulation() {
  // Generate a random alibi.
  char *alibi = generateAlibi();

  // Generate a random weather condition.
  char *weatherCondition = generateWeather();

  // Generate a random time of day.
  char *timeOfDay = generateTimeOfDay();

  // Print the weather simulation.
  printf("The weather simulation is as follows:\n");
  printf("Suspect: %s\n", suspects[rand() % 5]);
  printf("Alibi: %s\n", alibi);
  printf("Weather: %s\n", weatherCondition);
  printf("Time of day: %s\n", timeOfDay);
}

// Declare the main function.
int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Print the weather simulation.
  printWeatherSimulation();

  return 0;
}