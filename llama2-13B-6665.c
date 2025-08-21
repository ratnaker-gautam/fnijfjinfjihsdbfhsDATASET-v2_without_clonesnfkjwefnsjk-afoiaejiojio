//LLAMA2-13B DATASET v1.0 Category: Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MIN_LENGTH 10

void main() {
  srand(time(NULL));

  // Generate a random sentence
  char sentence[MAX_LENGTH];
  for (int i = 0; i < MAX_LENGTH; i++) {
    sentence[i] = 'a' + (rand() % 26);
  }

  // Print the sentence
  printf("%s\n", sentence);

  // Ask the user for input
  printf("Enter a number between %d and %d (inclusive): ", MIN_LENGTH, MAX_LENGTH);
  int length = getchar() - '0';

  // Generate a new sentence based on the input length
  char new_sentence[length];
  for (int i = 0; i < length; i++) {
    new_sentence[i] = 'a' + (rand() % 26);
  }

  // Print the new sentence
  printf("%s\n", new_sentence);

  // Ask the user if they want to generate another sentence
  printf("Do you want to generate another sentence? (y/n): ");
  char response = getchar();

  if (response == 'y') {
    // Generate another sentence and print it
    generate_sentence(new_sentence, length);
  } else {
    printf("Goodbye!\n");
  }

  return 0;
}

void generate_sentence(char sentence[], int length) {
  for (int i = 0; i < length; i++) {
    sentence[i] = 'a' + (rand() % 26);
  }
}