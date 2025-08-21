//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SAMPLES 1024

// A bunch of funny names for our arrays
int funny_array[MAX_SAMPLES];
int even_funnier_array[MAX_SAMPLES];
int the_funniest_array_ever[MAX_SAMPLES];

// A function that makes us laugh
void make_us_laugh(int *array, int length) {
  for (int i = 0; i < length; i++) {
    array[i] = rand() % 100;  // Fill the array with random numbers
  }
}

// A function that makes us cry
void make_us_cry(int *array, int length) {
  for (int i = 0; i < length; i++) {
    array[i] = 0;  // Zero out the array
  }
}

// A function that makes us smile
void make_us_smile(int *array, int length) {
  for (int i = 0; i < length; i++) {
    array[i] = array[i] + 10;  // Add 10 to each element
  }
}

// A function that makes us laugh out loud
void make_us_laugh_out_loud(int *array, int length) {
  for (int i = 0; i < length; i++) {
    array[i] = array[i] * 2;  // Double each element
  }
}

int main() {
  // Let's make the arrays laugh, cry, smile, and laugh out loud
  make_us_laugh(funny_array, MAX_SAMPLES);
  make_us_cry(even_funnier_array, MAX_SAMPLES);
  make_us_smile(the_funniest_array_ever, MAX_SAMPLES);
  make_us_laugh_out_loud(funny_array, MAX_SAMPLES);

  // Now let's print out the results
  printf("Funny array:\n");
  for (int i = 0; i < MAX_SAMPLES; i++) {
    printf("%d ", funny_array[i]);
  }
  printf("\n");

  printf("Even funnier array:\n");
  for (int i = 0; i < MAX_SAMPLES; i++) {
    printf("%d ", even_funnier_array[i]);
  }
  printf("\n");

  printf("The funniest array ever:\n");
  for (int i = 0; i < MAX_SAMPLES; i++) {
    printf("%d ", the_funniest_array_ever[i]);
  }
  printf("\n");

  return 0;
}