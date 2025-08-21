//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the character array to store the file contents
char file_contents[100000];

// Function to read the file contents into the character array
int read_file(char* filename) {
  // Open the file in read mode
  FILE *file = fopen(filename, "r");

  // Check if the file was opened successfully
  if (file == NULL) {
    return -1;
  }

  // Read the file contents into the character array
  int c = 0;
  int i = 0;
  while ((c = fgetc(file)) != EOF) {
    file_contents[i] = c;
    i++;
  }

  // Close the file
  fclose(file);

  return 0;
}

// Function to count the number of words in the character array
int count_words(char* text) {
  // Initialize the word count to 0
  int word_count = 0;

  // Check if the character array is not empty
  if (strlen(text) == 0) {
    return 0;
  }

  // Iterate over the character array
  for (int i = 0; i < strlen(text); i++) {
    // Check if the current character is a space or a newline character
    if (text[i] == ' ' || text[i] == '\n') {
      // If the current character is a space or a newline character, check if the previous character is not a space or a newline character
      if (i > 0 && text[i - 1] != ' ' && text[i - 1] != '\n') {
        // If the previous character is not a space or a newline character, increment the word count
        word_count++;
      }
    }
  }

  // Check if the last character in the character array is not a space or a newline character
  if (text[strlen(text) - 1] != ' ' && text[strlen(text) - 1] != '\n') {
    // If the last character in the character array is not a space or a newline character, increment the word count
    word_count++;
  }

  // Return the word count
  return word_count;
}

// Main function
int main(int argc, char* argv[]) {
  // Check if the user has provided a filename
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return -1;
  }

  // Read the file contents into the character array
  if (read_file(argv[1]) != 0) {
    printf("Error: Could not read the file %s\n", argv[1]);
    return -1;
  }

  // Count the number of words in the character array
  int word_count = count_words(file_contents);

  // Print the word count
  printf("The number of words in the file %s is: %d\n", argv[1], word_count);

  return 0;
}