//GEMINI-pro DATASET v1.0 Category: Educational ; Style: ultraprecise
#include <stdio.h>

// Define the maximum number of characters in a line of input.
#define MAX_LINE_LENGTH 1024

// Define the maximum number of lines in the input.
#define MAX_LINES 100

// Define the maximum number of words in a line.
#define MAX_WORDS 100

// Define the maximum length of a word.
#define MAX_WORD_LENGTH 100

// Define the maximum number of characters in a word.
#define MAX_CHARACTERS 256

// Declare the input buffer.
char input_buffer[MAX_LINE_LENGTH];

// Declare the array of lines.
char lines[MAX_LINES][MAX_LINE_LENGTH];

// Declare the array of words.
char words[MAX_WORDS][MAX_WORD_LENGTH];

// Declare the array of characters.
char characters[MAX_CHARACTERS];

// Declare the number of lines.
int num_lines;

// Declare the number of words.
int num_words;

// Declare the number of characters.
int num_characters;

// Declare the main function.
int main() {
  // Prompt the user to enter a string.
  printf("Enter a string: ");

  // Read the input string into the input buffer.
  fgets(input_buffer, MAX_LINE_LENGTH, stdin);

  // Parse the input string into lines.
  num_lines = 0;
  char *line = input_buffer;
  while (*line != '\0') {
    if (*line == '\n') {
      *line = '\0';
      strcpy(lines[num_lines], line + 1);
      num_lines++;
    }
    line++;
  }

  // Parse the lines into words.
  num_words = 0;
  for (int i = 0; i < num_lines; i++) {
    char *word = lines[i];
    while (*word != '\0') {
      if (*word == ' ') {
        *word = '\0';
        strcpy(words[num_words], word + 1);
        num_words++;
      }
      word++;
    }
  }

  // Parse the words into characters.
  num_characters = 0;
  for (int i = 0; i < num_words; i++) {
    char *character = words[i];
    while (*character != '\0') {
      characters[num_characters] = *character;
      num_characters++;
      character++;
    }
  }

  // Print the number of lines, words, and characters.
  printf("Number of lines: %d\n", num_lines);
  printf("Number of words: %d\n", num_words);
  printf("Number of characters: %d\n", num_characters);

  // Return 0 to indicate success.
  return 0;
}