//LLAMA2-13B DATASET v1.0 Category: Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 100

int main() {
  int i, j, random_num, guess;
  char secret_word[MAX_LENGTH];

  // Generate a random secret word
  srand(time(NULL));
  for (i = 0; i < MAX_LENGTH; i++) {
    secret_word[i] = 'a' + (rand() % 26);
  }

  // Print the secret word
  printf("My secret word is: %s\n", secret_word);

  // Ask the user to guess a letter
  printf("Guess a letter! ");
  scanf("%c", &guess);

  // Check if the guess is correct
  for (i = 0; i < MAX_LENGTH; i++) {
    if (guess == secret_word[i]) {
      printf("Great guess! You got it right!\n");
      break;
    }
  }

  // If the guess is not correct, print a hint
  if (i == MAX_LENGTH) {
    printf("Oops, that letter is not in the word. Here's a hint: %c appears in the word.\n",
           secret_word[0]);
  }

  // Keep asking the user to guess until they correctly guess the word
  while (1) {
    printf("Guess another letter! ");
    scanf("%c", &guess);
    for (i = 0; i < MAX_LENGTH; i++) {
      if (guess == secret_word[i]) {
        break;
      }
    }
    if (i == MAX_LENGTH) {
      printf("Oops, that letter is not in the word. Better luck next time!\n");
    }
  }

  return 0;
}