//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  int temp;  // Let's track the temperature like a nosy neighbor

  // Let's get the time so we can check how long our code takes to get too hot
  time_t start_time = time(NULL);

  // Generate a random temperature between -100 and 100 degrees Celsius, just to keep things interesting
  srand(time(NULL));
  temp = (rand() % 201) - 100;

  // Print a fancy welcome message, like a digital thermometer with a sense of humor
  printf("Welcome to the Temperature Monitor 3000! Where we measure heat and serve up laughter.\n");

  // Now, let's get into the real fun! We'll monitor the temperature like a hawk with a caffeine addiction
  while (1) {
    // Check if it's chilly or roasting
    if (temp < 0) {
      printf("Brrr! It's colder than a witch's you-know-what out there! Stay cozy, folks!\n");
    } else if (temp >= 0 && temp < 20) {
      printf("Ah, a perfect day for cuddling with a cup of hot cocoa and a good book.\n");
    } else if (temp >= 20 && temp < 30) {
      printf("It's getting toasty! Time to fire up the AC or take a dip in the pool.\n");
    } else if (temp >= 30 && temp < 40) {
      printf("Whew! The heat is on! Stay hydrated and seek some shade.\n");
    } else {
      printf("Holy smokes! It's hotter than a dragon's breath! Stay indoors and crank up the AC.\n");
    }

    // Let's spice things up with some random facts. Who needs boring temperature data anyway?
    switch (rand() % 5) {
      case 0:
        printf("Did you know that penguins can swim up to 20 miles per hour?\n");
        break;
      case 1:
        printf("The average lifespan of a goldfish is 10 years.\n");
        break;
      case 2:
        printf("The world's largest snowflake was 15 inches wide and 8 inches thick.\n");
        break;
      case 3:
        printf("A group of owls is called a parliament.\n");
        break;
      case 4:
        printf("The human brain uses about 20% of the body's energy.\n");
        break;
    }

    // Don't forget to update the temperature! We're not here to show static data.
    temp = (rand() % 201) - 100;

    // Let's keep this party going for as long as possible. Or at least until your computer overheats.
    time_t current_time = time(NULL);
    if (difftime(current_time, start_time) > 300) {
      printf("Whoa there! Our thermometer is getting a bit too spicy. Time to give it a break.\n");
      break;
    }
  }

  // Say goodbye with a flourish, like a comedian leaving the stage
  printf("Thanks for joining us, folks! Stay cool, stay informed, and remember to laugh often. Bye for now!\n");

  return 0;
}