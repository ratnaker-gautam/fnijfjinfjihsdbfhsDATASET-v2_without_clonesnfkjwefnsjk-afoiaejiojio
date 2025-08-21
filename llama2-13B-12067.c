//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

void rotate_text(char *text) {
  int i, j, k;
  char temp;

  for (i = 0; i < strlen(text); i++) {
    j = (i + 1) % strlen(text);
    temp = text[i];
    text[i] = text[j];
    text[j] = temp;
  }
}

int main() {
  char text[MAX_LENGTH];
  int guess;

  printf("Welcome to the Cryptic Text Adventure! \n");
  printf("You are about to embark on a puzzling journey through a maze of text. \n");
  printf("Your goal is to find the hidden treasure by solving a series of cryptic clues. \n");
  printf("Good luck! \n");

  // Initialize the text array with a random sequence of letters
  for (int i = 0; i < MAX_LENGTH; i++) {
    text[i] = 'a' + (rand() % 26);
  }

  // Display the starting text and ask the user to guess a letter
  printf("Here is the starting text: %s \n", text);
  printf("Guess a letter! ");
  scanf("%c", &guess);

  // Loop until the user correctly guesses the letter or the text is fully rotated
  while (1) {
    // Rotate the text and display the new sequence
    rotate_text(text);
    printf("Here is the new text: %s \n", text);

    // Ask the user to guess another letter
    printf("Guess another letter! ");
    scanf("%c", &guess);

    // Check if the user correctly guessed the letter
    if (guess == text[0]) {
      printf("Congratulations! You found the treasure! \n");
      break;
    }

    // If the user did not correctly guess the letter, rotate the text again
    rotate_text(text);
  }

  return 0;
}