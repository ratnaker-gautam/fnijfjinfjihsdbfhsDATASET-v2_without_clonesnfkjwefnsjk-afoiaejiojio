//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: single-threaded
/*
 * Word Frequency Counter in C
 *
 * A simple program to count the frequency of words in a text file.
 * The program is single-threaded and uses a simple approach to count the words.
 *
 * Usage: ./word_freq_counter <file_name>
 *
 * Example: ./word_freq_counter sample.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_FILE_NAME 100

int main(int argc, char *argv[]) {
  // Check if the file name is provided
  if (argc < 2) {
    printf("Usage: ./word_freq_counter <file_name>\n");
    return 1;
  }

  // Open the file
  FILE *fp = fopen(argv[1], "r");
  if (!fp) {
    printf("Failed to open file: %s\n", argv[1]);
    return 1;
  }

  // Initialize variables
  char word[MAX_WORD_LENGTH];
  char c;
  int word_count = 0;
  int word_length = 0;
  int char_count = 0;
  int word_freq[MAX_WORD_LENGTH];
  memset(word_freq, 0, sizeof(word_freq));

  // Read the file character by character
  while ((c = fgetc(fp)) != EOF) {
    // Check if the character is a word character
    if (isalpha(c)) {
      // Add the character to the word
      word[word_length++] = c;
      char_count++;
    } else {
      // Check if the word is not empty
      if (word_length > 0) {
        // Add the word to the frequency array
        word_freq[word_length]++;
        word_count++;
      }
      // Reset the word length
      word_length = 0;
    }
  }

  // Check if the last word is not empty
  if (word_length > 0) {
    // Add the last word to the frequency array
    word_freq[word_length]++;
    word_count++;
  }

  // Print the word frequency
  printf("Word Frequency\n");
  for (int i = 0; i < MAX_WORD_LENGTH; i++) {
    if (word_freq[i] > 0) {
      printf("%s: %d\n", word[i], word_freq[i]);
    }
  }

  // Print the total number of words
  printf("Total Words: %d\n", word_count);

  // Print the total number of characters
  printf("Total Characters: %d\n", char_count);

  // Close the file
  fclose(fp);

  return 0;
}