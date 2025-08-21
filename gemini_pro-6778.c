//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAX_WORDS 100
#define MAX_LEN 25

// Function prototypes
void print_instructions();
void generate_words(char words[][MAX_LEN]);
void start_test(char words[][MAX_LEN]);
void display_results(int wpm, int accuracy);

int main() {
  // Print instructions
  print_instructions();

  // Generate the words
  char words[MAX_WORDS][MAX_LEN];
  generate_words(words);

  // Start the test
  start_test(words);

  return 0;
}

void print_instructions() {
  printf("Welcome to the Typing Speed Test!\n");
  printf("Instructions:\n");
  printf("1. You will be given a list of words to type.\n");
  printf("2. Type the words as quickly and accurately as possible.\n");
  printf("3. The test will end when you have typed all the words.\n");
  printf("4. Your typing speed and accuracy will be displayed at the end of the test.\n");
  printf("Press any key to start the test.\n");
  getchar();
}

void generate_words(char words[][MAX_LEN]) {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the words
  for (int i = 0; i < MAX_WORDS; i++) {
    // Generate the length of the word
    int len = rand() % MAX_LEN + 1;

    // Generate the characters in the word
    for (int j = 0; j < len; j++) {
      words[i][j] = (char)(rand() % 26 + 'a');
    }

    // Null-terminate the word
    words[i][len] = '\0';
  }
}

void start_test(char words[][MAX_LEN]) {
  // Start the timer
  clock_t start = clock();

  // Get the current time
  time_t now = time(NULL);

  // Initialize the number of words typed and the number of errors
  int words_typed = 0;
  int errors = 0;

  // Loop through the words
  for (int i = 0; i < MAX_WORDS; i++) {
    // Get the user's input
    char input[MAX_LEN];
    scanf("%s", input);

    // Check if the user's input matches the word
    if (strcmp(input, words[i]) != 0) {
      errors++;
    }

    // Increment the number of words typed
    words_typed++;
  }

  // Stop the timer
  clock_t end = clock();

  // Calculate the elapsed time
  double elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

  // Calculate the words per minute
  int wpm = (int)((words_typed / 5) / elapsed_time * 60);

  // Calculate the accuracy
  int accuracy = (int)((1 - (double)errors / words_typed) * 100);

  // Display the results
  display_results(wpm, accuracy);
}

void display_results(int wpm, int accuracy) {
  printf("Your typing speed is %d words per minute.\n", wpm);
  printf("Your accuracy is %d%%.\n", accuracy);
}