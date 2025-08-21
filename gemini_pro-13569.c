//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 1
#define RAINY 2
#define SNOWY 3
#define WINDY 4
#define FOGGY 5

// Define the romantic phrases
#define LOVE "I love you more than words can say."
#define PASSION "My heart beats only for you."
#define AFFECTION "Your touch sets my soul aflame."
#define DEVOTION "I am eternally yours, my love."
#define FIDELITY "My loyalty to you is unbreakable."

// Get a random weather condition
int get_weather() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between 1 and 5
  int weather = rand() % 5 + 1;

  return weather;
}

// Get a random romantic phrase
char *get_phrase() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between 1 and 5
  int phrase = rand() % 5 + 1;

  // Return the corresponding phrase
  switch (phrase) {
    case 1:
      return LOVE;
    case 2:
      return PASSION;
    case 3:
      return AFFECTION;
    case 4:
      return DEVOTION;
    case 5:
      return FIDELITY;
    default:
      return NULL;
  }
}

// Print a romantic weather message
void print_message(int weather, char *phrase) {
  // Print the weather condition
  switch (weather) {
    case SUNNY:
      printf("The sun shines brightly, casting a warm glow upon our love.");
      break;
    case RAINY:
      printf("Raindrops dance in the sky, creating a symphony of love for us.");
      break;
    case SNOWY:
      printf("Snowflakes fall softly, painting a winter wonderland where our love thrives.");
      break;
    case WINDY:
      printf("The wind whispers secrets of our love, carried on the breath of nature.");
      break;
    case FOGGY:
      printf("A gentle fog envelops us, creating a dreamy atmosphere for our romance.");
      break;
    default:
      printf("The weather is unknown, but our love remains strong.");
      break;
  }

  // Print the romantic phrase
  printf(" %s\n", phrase);
}

// Main function
int main() {
  // Get a random weather condition
  int weather = get_weather();

  // Get a random romantic phrase
  char *phrase = get_phrase();

  // Print a romantic weather message
  print_message(weather, phrase);

  return 0;
}