//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in the file
#define MAX_WORDS 1000

// Define the structure of a word
typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} Word;

// Declare the array of words
Word words[MAX_WORDS];

// Declare the number of words in the file
int num_words = 0;

// Function to read the file and count the words
void count_words(char *filename) {
  // Open the file
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  // Read the file line by line
  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    // Get the length of the line
    int len = strlen(line);

    // Iterate over the line and count the words
    int i = 0;
    int start = 0;
    int end = 0;
    while (i < len) {
      // Skip whitespace characters
      while (isspace(line[i])) {
        i++;
      }

      // Start of a word
      if (i < len && !isspace(line[i])) {
        start = i;
      }

      // End of a word
      if (i < len && isspace(line[i])) {
        end = i - 1;
        int word_len = end - start + 1;

        // Check if the word is already in the array
        int found = 0;
        for (int j = 0; j < num_words; j++) {
          if (strncmp(line + start, words[j].word, word_len) == 0) {
            words[j].count++;
            found = 1;
            break;
          }
        }

        // If the word is not in the array, add it
        if (!found) {
          strncpy(words[num_words].word, line + start, word_len);
          words[num_words].word[word_len] = '\0';
          words[num_words].count = 1;
          num_words++;
        }
      }

      i++;
    }
  }

  // Close the file
  fclose(fp);
}

// Function to sort the array of words
void sort_words() {
  for (int i = 0; i < num_words - 1; i++) {
    for (int j = i + 1; j < num_words; j++) {
      if (strcmp(words[i].word, words[j].word) > 0) {
        Word temp = words[i];
        words[i] = words[j];
        words[j] = temp;
      }
    }
  }
}

// Function to print the array of words
void print_words() {
  for (int i = 0; i < num_words; i++) {
    printf("%s: %d\n", words[i].word, words[i].count);
  }
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user specified a filename
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Read the file and count the words
  count_words(argv[1]);

  // Sort the array of words
  sort_words();

  // Print the array of words
  print_words();

  return 0;
}