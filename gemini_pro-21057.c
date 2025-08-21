//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Romeo and Juliet names
char *romeoNames[] = {"Romeo", "Mercutio", "Tybalt", "Paris", "Lord Capulet", "Lady Capulet", "Nurse"};
char *julietNames[] = {"Juliet", "Rosaline", "Lady Montague", "Lord Montague"};

// Conspiracy theories
char *theories[] = {
  "The Earth is flat.",
  "The moon landing was faked.",
  "9/11 was an inside job.",
  "The government is hiding aliens.",
  "The Illuminati controls the world.",
  "JFK was assassinated by the CIA.",
  "Princess Diana was murdered by the royal family.",
  "Elvis Presley is still alive.",
  "Bigfoot is real.",
  "The Loch Ness Monster is real.",
  "The Bermuda Triangle is a portal to another dimension.",
  "Crop circles are created by aliens.",
  "The Roswell UFO incident was a government cover-up.",
  "The Bilderberg Group is a secret society that controls the world.",
  "The New World Order is a plan to create a one-world government.",
};

// Generate a random name and theory
char *generateName() {
  int nameIndex = rand() % (sizeof(romeoNames) / sizeof(romeoNames[0]));
  return romeoNames[nameIndex];
}

char *generateTheory() {
  int theoryIndex = rand() % (sizeof(theories) / sizeof(theories[0]));
  return theories[theoryIndex];
}

// Print the conspiracy theory
void printTheory(char *name, char *theory) {
  printf("%s: %s\n", name, theory);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate 100 conspiracy theories
  for (int i = 0; i < 100; i++) {
    char *name = generateName();
    char *theory = generateTheory();
    printTheory(name, theory);
  }

  return 0;
}