//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20

// Function to generate a random sentence
void generate_sentence(char *sentence) {
  int i, j, word_count = 0;
  char words[MAX_WORD_LENGTH][20];

  // Generate random words
  for (i = 0; i < MAX_WORD_LENGTH; i++) {
    words[i][0] = 'a' + (rand() % 26); // Generate random letter
    words[i][1] = ' '; // Add space at the end of each word
  }

  // Join words to form a sentence
  for (i = 0; i < MAX_WORD_LENGTH; i++) {
    sentence[word_count++] = words[i][0];
    if (i != MAX_WORD_LENGTH - 1) {
      sentence[word_count++] = ' '; // Add space between words
    }
  }
  sentence[word_count++] = '\0'; // Add null terminator
}

// Function to print the sentence in a creative way
void print_sentence(char *sentence) {
  int i, j;

  // Print each word on a separate line
  for (i = 0; sentence[i] != '\0'; i++) {
    if (sentence[i] == ' ') {
      // Print a space as a line break
      printf("   ");
    } else {
      // Print the word in bold
      printf("\033[1m%c\033[0m", sentence[i]);
    }
  }
}

int main() {
  char sentence[MAX_SENTENCE_LENGTH];

  // Generate a random sentence
  generate_sentence(sentence);

  // Print the sentence in a creative way
  print_sentence(sentence);

  return 0;
}