//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the fortunes
char *fortunes[] = {
  "A beautiful, smart, and loving person will be coming into your life.",
  "A dubious friend may be an enemy in camouflage.",
  "A faithful friend is a strong defense.",
  "A fresh start will put you on your way.",
  "A golden egg of opportunity falls into your lap this month.",
  "A good friendship is like a sturdy shelter.",
  "A journey of a thousand leagues begins beneath your feet.",
  "A kind word will get you farther than a gun.",
  "A lifetime of happiness lies ahead of you.",
  "A man with a watch knows what time it is. A man with two watches is never sure.",
  "A new perspective will come with the new year.",
  "A penny saved is a penny earned.",
  "A person of words and not deeds is like a garden full of weeds.",
  "A quick temper will make a fool of you.",
  "A single conversation across the table with a wise man is worth a month's study of books.",
  "A smooth sea never made a skilled sailor.",
  "A soft answer turns away wrath.",
  "A stitch in time saves nine.",
  "A tree is known by its fruit; a man by his deeds.",
  "A wise man can see more from the bottom of a well than a fool can from a mountaintop.",
  "Absence makes the heart grow fonder.",
  "Actions speak louder than words.",
  "Adversity is the mother of invention.",
  "All good things must come to an end.",
  "All that glitters is not gold.",
  "All the world loves a lover.",
  "An apple a day keeps the doctor away.",
  "An early bird gets the worm.",
  "Anything worth doing is worth doing well.",
  "April showers bring May flowers."
};

// Get a random fortune
char *get_fortune() {
  // Get the current time
  time_t t;
  time(&t);

  // Initialize the random number generator
  srand(t);

  // Get a random index
  int index = rand() % (sizeof(fortunes) / sizeof(char *));

  // Return the fortune
  return fortunes[index];
}

// Main function
int main() {
  // Get a random fortune
  char *fortune = get_fortune();

  // Print the fortune
  printf("%s\n", fortune);

  return 0;
}