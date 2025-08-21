//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Alien language alphabet
char *alienAlphabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

// Define the English language alphabet
char *englishAlphabet = "etaoinshrdlcumwfgypbvkjxqzETAOINSHRDLCUMWFGYPBVKJXQZ";

// Define the translation table
char translationTable[256];

// Initialize the translation table
void initTranslationTable() {
  for (int i = 0; i < 256; i++) {
    translationTable[i] = i;
  }
  for (int i = 0; i < 52; i++) {
    translationTable[(int) alienAlphabet[i]] = englishAlphabet[i];
    translationTable[(int) englishAlphabet[i]] = alienAlphabet[i];
  }
}

// Translate a string from Alien to English
char *translateAlienToEnglish(char *alienString) {
  char *englishString = malloc(strlen(alienString) + 1);
  for (int i = 0; i < strlen(alienString); i++) {
    englishString[i] = translationTable[(int) alienString[i]];
  }
  englishString[strlen(alienString)] = '\0';
  return englishString;
}

// Translate a string from English to Alien
char *translateEnglishToAlien(char *englishString) {
  char *alienString = malloc(strlen(englishString) + 1);
  for (int i = 0; i < strlen(englishString); i++) {
    alienString[i] = translationTable[(int) englishString[i]];
  }
  alienString[strlen(englishString)] = '\0';
  return alienString;
}

// Get a string from the user
char *getInputString() {
  char *inputString = NULL;
  size_t inputStringLength = 0;
  getline(&inputString, &inputStringLength, stdin);
  return inputString;
}

// Print a string to the console
void printString(char *string) {
  printf("%s", string);
}

// Main function
int main() {
  // Initialize the translation table
  initTranslationTable();

  // Get the input string from the user
  char *inputString = getInputString();

  // Translate the input string from Alien to English
  char *englishString = translateAlienToEnglish(inputString);

  // Print the translated string to the console
  printString(englishString);

  // Free the allocated memory
  free(inputString);
  free(englishString);

  return 0;
}