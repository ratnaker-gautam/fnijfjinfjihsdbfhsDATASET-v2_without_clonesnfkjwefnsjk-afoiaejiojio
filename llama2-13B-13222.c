//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Function to generate a random word
void generate_word(char *word) {
  int i, j;
  for (i = 0; i < 5; i++) {
    word[i] = 'a' + (rand() % 26);
  }
  word[5] = '\0';
}

// Function to reverse a string
void reverse_string(char *str) {
  int i, j;
  for (i = 0; i < strlen(str); i++) {
    j = strlen(str) - i - 1;
    str[i] = str[j];
  }
}

// Function to print a sentence in a scrambled order
void print_scrambled_sentence(char *sentence) {
  int i, j;
  for (i = 0; i < strlen(sentence); i++) {
    j = rand() % strlen(sentence);
    printf("%c", sentence[j]);
  }
  printf("\n");
}

int main() {
  char word1[MAX_LENGTH], word2[MAX_LENGTH], word3[MAX_LENGTH];
  char sentence[MAX_LENGTH];

  // Generate a random word
  generate_word(word1);
  printf("Word 1: %s\n", word1);

  // Generate another random word
  generate_word(word2);
  printf("Word 2: %s\n", word2);

  // Generate a random sentence using the two words
  sprintf(sentence, "The %s %s", word1, word2);
  print_scrambled_sentence(sentence);

  // Reverse the sentence and print it
  reverse_string(sentence);
  print_scrambled_sentence(sentence);

  return 0;
}