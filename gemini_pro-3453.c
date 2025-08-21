//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a line of text
#define MAX_LINE_LENGTH 1024

// Define the maximum number of lines of text
#define MAX_LINES 100

// Define the maximum number of characters in a word
#define MAX_WORD_LENGTH 32

// Declare the array of lines of text
char lines[MAX_LINES][MAX_LINE_LENGTH];

// Declare the array of words
char words[MAX_LINES * MAX_WORD_LENGTH];

// Declare the number of lines of text
int num_lines;

// Declare the number of words
int num_words;

// Declare the current line number
int current_line;

// Declare the current word number
int current_word;

// Declare the current character
char current_char;

// Get the next line of text from the input file
char *get_next_line() {
  // If we have reached the end of the file, return NULL
  if (current_line >= num_lines) {
    return NULL;
  }

  // Return the current line of text
  return lines[current_line++];
}

// Get the next word from the current line of text
char *get_next_word() {
  // If we have reached the end of the line, return NULL
  if (current_word >= num_words) {
    return NULL;
  }

  // Return the current word
  return words[current_word++];
}

// Print the current line of text
void print_current_line() {
  printf("%s\n", lines[current_line]);
}

// Print the current word
void print_current_word() {
  printf("%s ", words[current_word]);
}

// Print all the lines of text
void print_all_lines() {
  for (int i = 0; i < num_lines; i++) {
    printf("%s\n", lines[i]);
  }
}

// Print all the words
void print_all_words() {
  for (int i = 0; i < num_words; i++) {
    printf("%s ", words[i]);
  }
}

// Main function
int main() {
  // Open the input file
  FILE *input_file = fopen("input.txt", "r");
  if (input_file == NULL) {
    printf("Error opening input file\n");
    return 1;
  }

  // Read the lines of text from the input file
  while (fgets(lines[num_lines], MAX_LINE_LENGTH, input_file) != NULL) {
    num_lines++;
  }

  // Close the input file
  fclose(input_file);

  // Tokenize the lines of text
  for (int i = 0; i < num_lines; i++) {
    char *line = lines[i];

    // Get the next word from the line
    while ((words[num_words] = strtok(line, " ")) != NULL) {
      num_words++;

      // Get the next line from the input file
      line = NULL;
    }
  }

  // Print the lines of text
  print_all_lines();

  // Print the words
  print_all_words();

  return 0;
}