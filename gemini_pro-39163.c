//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Initialize the paranoia level to maximum
int paranoia = 100;

// Define the possible fortunes
char *fortunes[] = {
  "Your future is bright.",
  "You will find success in your endeavors.",
  "Beware of the unknown and keep your wits about you.",
  "You will be tested, but you will overcome.",
  "The path ahead is full of danger, but you will find your way."
};

// Get a random fortune
char *get_fortune() {
  // Seed the random number generator with the current time
  srand(time(NULL));

  // Generate a random number between 0 and the number of fortunes
  int index = rand() % 5;

  // Return the fortune at the generated index
  return fortunes[index];
}

// Check if the user is paranoid
int is_paranoid() {
  // Check if the paranoia level is above a certain threshold
  return paranoia > 50;
}

// Tell the user their fortune
void tell_fortune() {
  // Get the user's fortune
  char *fortune = get_fortune();

  // Check if the user is paranoid
  if (is_paranoid()) {
    // If the user is paranoid, give them a cryptic fortune
    fortune = "The future is uncertain. Be prepared for anything.";
  }

  // Print the user's fortune
  printf("Your fortune: %s\n", fortune);
}

int main() {
  // Tell the user their fortune
  tell_fortune();

  return 0;
}