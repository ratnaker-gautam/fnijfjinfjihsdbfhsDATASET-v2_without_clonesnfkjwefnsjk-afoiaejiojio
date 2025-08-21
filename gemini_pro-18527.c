//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the input string.
#define MAX_STRING_SIZE 1024

// Define the maximum number of words in the input string.
#define MAX_WORDS_SIZE 100

// Define the maximum size of a word.
#define MAX_WORD_SIZE 32

// Define the number of threads to use.
#define NUM_THREADS 4

// Define the thread function.
void *thread_function(void *arg) {
  // Get the input string.
  char *input_string = (char *)arg;

  // Get the number of words in the input string.
  int num_words = 0;
  char *word = strtok(input_string, " ");
  while (word != NULL) {
    num_words++;
    word = strtok(NULL, " ");
  }

  // Allocate memory for the words.
  char **words = (char **)malloc(sizeof(char *) * num_words);

  // Get the words from the input string.
  word = strtok(input_string, " ");
  int i = 0;
  while (word != NULL) {
    words[i] = (char *)malloc(sizeof(char) * (strlen(word) + 1));
    strcpy(words[i], word);
    word = strtok(NULL, " ");
    i++;
  }

  // Sort the words.
  qsort(words, num_words, sizeof(char *), strcmp);

  // Print the sorted words.
  for (i = 0; i < num_words; i++) {
    printf("%s\n", words[i]);
  }

  // Free the memory allocated for the words.
  for (i = 0; i < num_words; i++) {
    free(words[i]);
  }
  free(words);

  return NULL;
}

// Main function.
int main(int argc, char **argv) {
  // Get the input string.
  char *input_string = NULL;
  size_t input_string_size = 0;
  getline(&input_string, &input_string_size, stdin);

  // Create the threads.
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, input_string);
  }

  // Join the threads.
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Free the memory allocated for the input string.
  free(input_string);

  return 0;
}