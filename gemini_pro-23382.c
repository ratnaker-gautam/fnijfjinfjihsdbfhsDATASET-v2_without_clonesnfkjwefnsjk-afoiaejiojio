//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Knuth-style constants
#define iota     0
#define epsilon  0
#define kappa    0.5
#define lambda   1
#define omega  (1 + sqrt(5)) / 2

// Program settings
#define MAX_WORDS 100
#define MAX_LEN   100
#define TIME_LIMIT 60

// Global variables
char *words[MAX_WORDS];
int word_count;
clock_t start_time;

// Function prototypes
void init_words();
void get_words();
void print_words();
void start_timer();
double stop_timer();
void print_results(double elapsed_time);

int
main(void) {
  // Initialize the words
  init_words();

  // Get the words from the user
  get_words();

  // Print the words
  print_words();

  // Start the timer
  start_timer();

  // Wait for the user to finish typing
  while (getchar() != '\n');

  // Stop the timer
  double elapsed_time = stop_timer();

  // Print the results
  print_results(elapsed_time);

  return 0;
}

void
init_words() {
  // Initialize the word list
  for (int i = 0; i < MAX_WORDS; i++) {
    words[i] = NULL;
  }

  // Set the word count to 0
  word_count = 0;
}

void
get_words() {
  // Get the words from the user
  printf("Enter up to %d words, one per line:\n", MAX_WORDS);
  for (int i = 0; i < MAX_WORDS; i++) {
    words[i] = malloc(MAX_LEN);
    scanf("%s", words[i]);
    word_count++;
  }
}

void
print_words() {
  // Print the words
  printf("\nWords:\n");
  for (int i = 0; i < word_count; i++) {
    printf("%s\n", words[i]);
  }
}

void
start_timer() {
  // Start the timer
  start_time = clock();
}

double
stop_timer() {
  // Stop the timer
  clock_t end_time = clock();

  // Return the elapsed time in seconds
  return (double)(end_time - start_time) / CLOCKS_PER_SEC;
}

void
print_results(double elapsed_time) {
  // Calculate the words per minute
  double wpm = (double)word_count / elapsed_time * 60;

  // Print the results
  printf("\nResults:\n");
  printf("Elapsed time: %.2f seconds\n", elapsed_time);
  printf("Words per minute: %.2f\n", wpm);
}