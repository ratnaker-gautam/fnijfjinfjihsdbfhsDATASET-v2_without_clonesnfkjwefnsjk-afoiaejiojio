//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_WORD "happiness"

int main() {
  // Define the magic word list
  char* magic_words[5] = {"happiness", "love", "smile", "laughter", "rainbow"};

  // Define the sentence to check
  char sentence[100];
  printf("Enter a sentence to check: ");
  fgets(sentence, 100, stdin);

  // Check for spell errors
  int errors = 0;
  for (int i = 0; i < strlen(sentence); i++) {
    for (int j = 0; j < 5; j++) {
      if (strchr(sentence + i, magic_words[j][0]) != NULL) {
        // Found a magic word! 🎉
        printf("Yay! I found a magic word! 🎉\n");
        errors = 0; // Reset errors
        break; // Break out of the loop
      }
    }
    if (errors == 0) {
      // No magic words found, so add an error
      printf("Oops! I found an error! 😔\n");
      errors++;
    }
  }

  // Print the final result
  if (errors == 0) {
    printf("Your sentence is magical! 🧝‍♀️\n");
  } else {
    printf("Your sentence needs a little magic! ✨\n");
  }

  // Add some randomness to the program
  srand(time(NULL));
  for (int i = 0; i < 10; i++) {
    char* word = magic_words[rand() % 5];
    printf("Did you know that %s is a magical word? 😄\n", word);
  }

  return 0;
}