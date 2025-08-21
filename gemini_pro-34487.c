//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Thankful Fortune Teller
// 
// This program provides a grateful outlook on your fortune.
// It generates a random fortune and expresses gratitude for
// the positive aspects of it.

// Array of possible fortunes
char *fortunes[] = {
  "Today, you will be grateful for the love and support of your friends and family.",
  "Today, you will be grateful for the opportunity to learn and grow.",
  "Today, you will be grateful for the beauty of nature.",
  "Today, you will be grateful for the food on your table.",
  "Today, you will be grateful for the roof over your head.",
  "Today, you will be grateful for the opportunity to make a difference in the world.",
  "Today, you will be grateful for the simple things in life.",
  "Today, you will be grateful for the challenges that make you stronger.",
  "Today, you will be grateful for the lessons you have learned.",
  "Today, you will be grateful for the opportunity to live another day."
};

// Function to generate a random fortune
char *get_fortune() {
  // Seed the random number generator with the current time
  srand(time(NULL));

  // Generate a random number between 0 and the number of fortunes
  int index = rand() % (sizeof(fortunes) / sizeof(char *));

  // Return the fortune at the generated index
  return fortunes[index];
}

// Function to print the fortune and express gratitude
void print_fortune() {
  // Generate a random fortune
  char *fortune = get_fortune();

  // Print the fortune
  printf("Your fortune for today is:\n\n%s\n\n", fortune);

  // Express gratitude
  printf("I am grateful for the positive aspects of this fortune.\n");
  printf("I am grateful for the opportunity to learn and grow.\n");
  printf("I am grateful for the people in my life who support me.\n");
  printf("I am grateful for the simple things in life.\n");

  // Thank the user
  printf("\nThank you for using the Thankful Fortune Teller.\n");
  printf("I hope you have a grateful day!\n");
}

int main() {
  // Print the fortune and express gratitude
  print_fortune();

  return 0;
}