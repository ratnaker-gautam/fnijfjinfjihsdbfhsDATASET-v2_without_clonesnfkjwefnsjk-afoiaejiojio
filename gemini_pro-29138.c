//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum text length
#define MAX_TEXT_LENGTH 1000

// Define the number of words in the test
#define NUM_WORDS 100

// Declare the global variables
char text[MAX_TEXT_LENGTH];
int wordCount;
int characterCount;
double wpm;

// Generate random text
void generateText() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number of words
  wordCount = rand() % NUM_WORDS + 1;

  // Generate a random number of characters
  characterCount = rand() % (wordCount * 10) + 1;

  // Generate the text
  for (int i = 0; i < characterCount; i++) {
    text[i] = 'a' + rand() % 26;
  }
}

// Calculate the WPM
void calculateWPM() {
  // Calculate the WPM
  wpm = (double)wordCount / 5 * 60;
}

// Print the results
void printResults() {
  // Print the text
  printf("Text: %s\n", text);

  // Print the word count
  printf("Word count: %d\n", wordCount);

  // Print the character count
  printf("Character count: %d\n", characterCount);

  // Print the WPM
  printf("WPM: %.2f\n", wpm);
}

// Main function
int main() {
  // Generate the text
  generateText();

  // Calculate the WPM
  calculateWPM();

  // Print the results
  printResults();

  return 0;
}