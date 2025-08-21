//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define POEM_LENGTH 100

// Function to generate a random word from a list of words
void get_random_word(char *word) {
  int i;
  for (i = 0; i < 10; i++) {
    word[i] = 'a' + (rand() % 26);
  }
}

// Function to shuffle the words in the poem
void shuffle_poem(char *poem) {
  int i, j;
  char temp;
  for (i = 0; i < POEM_LENGTH; i++) {
    for (j = i + 1; j < POEM_LENGTH; j++) {
      temp = poem[i];
      poem[i] = poem[j];
      poem[j] = temp;
    }
  }
}

// Function to reverse the words in the poem
void reverse_poem(char *poem) {
  int i, j;
  char temp;
  for (i = 0; i < POEM_LENGTH; i++) {
    temp = poem[i];
    for (j = i + 1; j < POEM_LENGTH; j++) {
      poem[j] = temp;
    }
  }
}

// Function to remove all vowels from the poem
void remove_vowels(char *poem) {
  int i;
  for (i = 0; i < POEM_LENGTH; i++) {
    if (poem[i] == 'a' || poem[i] == 'e' || poem[i] == 'i' || poem[i] == 'o' || poem[i] == 'u') {
      poem[i] = '_';
    }
  }
}

int main() {
  char poem[POEM_LENGTH];
  char new_poem[POEM_LENGTH];
  int i;

  // Read in the poem from the user
  printf("Enter a poem (%d characters maximum): ", POEM_LENGTH);
  fgets(poem, POEM_LENGTH, stdin);

  // Shuffle the words in the poem
  shuffle_poem(poem);

  // Remove all vowels from the poem
  remove_vowels(poem);

  // Reverse the words in the poem
  reverse_poem(poem);

  // Print the new poem
  printf("Here is the new poem:\n%s\n", poem);

  return 0;
}