//LLAMA2-13B DATASET v1.0 Category: Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 1024
#define MAX_NUMBER_OF_WORDS 10

// Function to generate a random word
void generate_word(char *word) {
  int i, j;
  for (i = 0; i < MAX_NUMBER_OF_WORDS; i++) {
    // Generate a random letter
    char letter = 'a' + (rand() % 26);

    // Append the letter to the word
    word[i] = letter;

    // Check if the word is complete
    if (i == MAX_NUMBER_OF_WORDS - 1) {
      break;
    }
  }
}

// Function to generate a random sentence
void generate_sentence(char *sentence, int max_length) {
  int i;
  for (i = 0; i < max_length; i++) {
    // Generate a random word
    char word[MAX_STRING_LENGTH];
    generate_word(word);

    // Append the word to the sentence
    sentence[i] = word[0];
  }
}

int main() {
  char sentence[MAX_STRING_LENGTH];
  generate_sentence(sentence, MAX_STRING_LENGTH);

  // Print the sentence
  printf("The sentence is: %s\n", sentence);

  // Generate a random sentence again
  generate_sentence(sentence, MAX_STRING_LENGTH);

  // Print the second sentence
  printf("The second sentence is: %s\n", sentence);

  return 0;
}