//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 1024
#define PATTERN "Happy Coding!"

int main() {
  // Let's get started! 🎉
  printf("Welcome to the land of Happy Coding!\n");

  // First, we'll check if you're feeling lucky today... 🍀
  int lucky = (rand() % 10) + 1;
  printf("You're feeling %d times lucky today! 😄\n", lucky);

  // Now, let's play a game of "Happy Coding"! 🎮
  char word[MAX_LEN];
  int found = 0;
  printf("Guess a word related to Happy Coding: ");
  fgets(word, MAX_LEN, stdin);

  // Check if the word is in the list of "Happy Coding" words... 🤔
  if (strstr(word, PATTERN) != NULL) {
    found = 1;
    printf("Yay! You found a Happy Coding word! 🎉\n");
  } else {
    found = 0;
    printf("Boo! That's not a Happy Coding word. 😔\n");
  }

  // Let's keep playing until you find a word... 🤪
  while (!found) {
    // Generate a new word to guess... 🤔
    char *new_word = "Happy Coding!";
    int len = strlen(new_word);
    srand(time(NULL));
    for (int i = 0; i < len; i++) {
      new_word[i] = 'a' + (rand() % 26);
    }
    printf("Try guessing the word: %s\n", new_word);

    // Check if the word is found... 🤔
    found = strstr(word, new_word) != NULL;
  }

  // Congratulations! You found all the Happy Coding words! 🎉
  printf("You found all the Happy Coding words! 😄\n");

  return 0;
}