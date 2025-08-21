//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Define a structure to store the translation table
typedef struct {
  char english[20];
  char alien[50];
} TranslationTable;

// Function to initialize the translation table
void initTranslationTable(TranslationTable *table) {
  strcpy(table->english, "Hello");
  strcpy(table->alien, "Xxglll");

  strcpy(table->english, "World");
  strcpy(table->alien, "Wrrld");

  strcpy(table->english, "How");
  strcpy(table->alien, "Hw");

  strcpy(table->english, "Are");
  strcpy(table->alien, "Ar");

  strcpy(table->english, "You");
  strcpy(table->alien, "Yu");
}

// Function to translate English to Alien language
void translate(char *english, char *alien, TranslationTable *table) {
  int i, j;
  bool found = false;

  // Loop through the translation table
  for (i = 0; i < 5; i++) {
    // Check if the English word matches the current entry in the table
    if (strcmp(english, table->english) == 0) {
      // If a match is found, copy the corresponding Alien word to the output string
      strcpy(alien, table->alien);
      found = true;
      break;
    }
  }

  // If no match is found, copy the original English word to the output string
  if (!found) {
    strcpy(alien, english);
  }
}

int main() {
  char english[100];
  char alien[100];
  TranslationTable table;

  // Initialize the translation table
  initTranslationTable(&table);

  // Prompt the user to enter a sentence in English
  printf("Enter a sentence in English: ");
  fgets(english, 100, stdin);

  // Remove the newline character from the input string
  english[strcspn(english, "\n")] = '\0';

  // Convert the English sentence to Alien language
  char *token = strtok(english, " ");
  while (token!= NULL) {
    translate(token, alien, &table);
    printf("%s ", alien);
    token = strtok(NULL, " ");
  }

  return 0;
}