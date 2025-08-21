//LLAMA2-13B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3

void generate_random_words(char** words, int* num_words) {
  int i, j, k;
  char word[MAX_WORD_LENGTH + 1];
  char letters[26];
  int letter_count = 0;

  // Initialize the word array and the number of words
  *num_words = 0;
  for (i = 0; i < 26; i++) {
    letters[i] = 'a' + i;
  }

  // Generate random words
  for (i = 0; i < 10; i++) {
    // Generate a random letter
    j = rand() % 26;
    word[0] = letters[j];

    // Generate a random length for the word
    k = rand() % (MAX_WORD_LENGTH - MIN_WORD_LENGTH + 1) + MIN_WORD_LENGTH;

    // Append the letter to the word
    for (int l = 1; l < k; l++) {
      word[l] = letters[rand() % 26];
    }

    // Check if the word is valid
    if (isalpha(word[0]) && isalpha(word[1]) && isalpha(word[k - 1]) && word[0] != word[1] && word[0] != word[k - 1]) {
      // Add the word to the array
      words[(*num_words)++] = word;
    }
  }
}

int main() {
  char** words;
  int num_words;

  // Generate random words
  generate_random_words(&words, &num_words);

  // Print the words
  for (int i = 0; i < num_words; i++) {
    printf("%s\n", words[i]);
  }

  return 0;
}