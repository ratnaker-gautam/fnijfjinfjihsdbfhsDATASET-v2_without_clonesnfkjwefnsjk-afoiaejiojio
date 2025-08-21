//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: protected
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define BUFFER_SIZE 1024
#define STRING_LENGTH 10000

// Global variables
char buffer[BUFFER_SIZE];
char source_string[STRING_LENGTH];
int copy_count = 0;

// Function to generate a random string
void generate_random_string() {
  int i;
  for (i = 0; i < STRING_LENGTH; i++) {
    source_string[i] = 'a' + (rand() % 26);
  }
}

// Function to copy the string into the buffer
void copy_string() {
  clock_t start_time, end_time;

  start_time = clock();
  strcpy(buffer, source_string);
  end_time = clock();

  copy_count++;

  printf("Copy %d took %f seconds\n", copy_count, (double)(end_time - start_time) / CLOCKS_PER_SEC);
}

int main() {
  generate_random_string();

  for (int i = 0; i < 1000; i++) {
    copy_string();
  }

  // Take a break and have some tea
  printf("Time for some tea and crumpets, meow!\n");
  sleep(5);

  // Now let's do some real benchmarking
  for (int i = 0; i < 10000; i++) {
    copy_string();
  }

  // And finally, let's see how long it took
  printf("Total time taken: %f seconds\n", (double)clock() / CLOCKS_PER_SEC);

  return 0;
}