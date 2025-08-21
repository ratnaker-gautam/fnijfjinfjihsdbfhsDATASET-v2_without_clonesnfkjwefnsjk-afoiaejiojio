//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100  // Number of words to type

char words[N][20];  // Array of words

void generate_words() {
  // Generate a list of random words
  for (int i = 0; i < N; i++) {
    // Generate a random length for the word
    int len = rand() % 10 + 1;

    // Generate the word
    for (int j = 0; j < len; j++) {
      words[i][j] = (rand() % 26) + 'a';
    }
    words[i][len] = '\0';
  }
}

void print_words() {
  // Print the list of words
  for (int i = 0; i < N; i++) {
    printf("%s ", words[i]);
  }
  printf("\n");
}

void type_test() {
  // Get the current time
  time_t start_time = time(NULL);

  // Get the user's input
  char input[N * 20];
  scanf("%s", input);

  // Get the current time
  time_t end_time = time(NULL);

  // Calculate the typing speed
  float typing_speed = (float)N / (end_time - start_time);

  // Print the typing speed
  printf("Your typing speed is: %.2f words per minute\n", typing_speed);
}

int main() {
  // Generate the words
  generate_words();

  // Print the words
  print_words();

  // Start the typing test
  type_test();

  return 0;
}