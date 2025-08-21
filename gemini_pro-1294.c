//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the arrays of conspiracy theories
char *secretSocieties[] = {
  "The Illuminati",
  "The Bilderberg Group",
  "The Freemasons",
  "The Trilateral Commission",
  "The Bohemian Grove"
};

char *governmentConspiracies[] = {
  "9/11 was an inside job",
  "The moon landing was faked",
  "The JFK assassination was a conspiracy",
  "The government is hiding the truth about UFOs",
  "The government is using mind control on the population"
};

char *celebrityConspiracies[] = {
  "Elvis Presley is still alive",
  "Tupac Shakur faked his own death",
  "Beyoncé is a member of the Illuminati",
  "Tom Cruise is a Scientologist",
  "Avril Lavigne was replaced by a clone"
};

// Get a random number between 0 and the length of the array
int getRandomNumber(int length) {
  return rand() % length;
}

// Generate a random conspiracy theory
char *generateConspiracyTheory() {
  int secretSocietyIndex = getRandomNumber(sizeof(secretSocieties) / sizeof(char *));
  int governmentConspiracyIndex = getRandomNumber(sizeof(governmentConspiracies) / sizeof(char *));
  int celebrityConspiracyIndex = getRandomNumber(sizeof(celebrityConspiracies) / sizeof(char *));

  // Return a formatted conspiracy theory
  return "I believe that %s is secretly controlling %s, and that %s is involved in the plot.";
}

// Print the conspiracy theory to the console
void printConspiracyTheory(char *conspiracyTheory) {
  printf("%s\n", conspiracyTheory);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate 100 conspiracy theories
  for (int i = 0; i < 100; i++) {
    char *conspiracyTheory = generateConspiracyTheory();
    printConspiracyTheory(conspiracyTheory);
  }

  return 0;
}