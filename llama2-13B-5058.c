//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_WORD "happiness"

int main() {
  // Define a list of words to check
  char words[5][20] = {
    "happy", "sad", "smile", "frown", "magic"
  };

  // Define a list of possible corrections
  char corrections[5][20] = {
    "happier", "sadder", "smiler", "frowner", "more magic"
  };

  // Get the user's input
  char input[20];
  printf("Please enter a word: ");
  fgets(input, 20, stdin);

  // Check if the word is in the list of words to check
  for (int i = 0; i < 5; i++) {
    if (strcmp(words[i], input) == 0) {
      // If it is, print a happy message
      printf("Oh my gosh, you're so %s today! 😊\n", words[i]);
      break;
    }
  }

  // If the word is not in the list, print a sad message
  if (input[0] == '\0') {
    printf("Oh noes! 😔 It looks like you didn't enter a word. 😔\n");
    return 1;
  }

  // Check if the word is spelled correctly
  for (int i = 0; i < 5; i++) {
    if (strcmp(input, words[i]) == 0) {
      // If it is, print a happy message
      printf("Yay! 🎉 You spelled %s correctly! 🎉\n", words[i]);
      break;
    }
  }

  // If the word is not spelled correctly, print a sad message
  if (input[0] == '\0') {
    printf("Oh dear! 😔 It looks like you made a spelling mistake. 😔\n");
    return 1;
  }

  // Check if the word is magic
  if (strcmp(input, MAGIC_WORD) == 0) {
    // If it is, print a happy message
    printf("Wow! 😮 You said the magic word! 😮\n");
  }

  // Print a list of possible corrections
  for (int i = 0; i < 5; i++) {
    printf("%s\n", corrections[i]);
  }

  return 0;
}