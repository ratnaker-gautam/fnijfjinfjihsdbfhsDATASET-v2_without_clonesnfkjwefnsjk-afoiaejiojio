//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// define a constant for the number of elephants
#define ELEPHANTS 10

// define a function to generate a random number between 1 and 10
int random_num(void) {
  return (rand() % 10) + 1;
}

// define a function to print a message
void print_message(const char *message) {
  printf("%s\n", message);
}

int main() {
  // initialize the elephants
  int elephants[ELEPHANTS] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

  // generate a random number of peanuts for each elephant
  for (int i = 0; i < ELEPHANTS; i++) {
    elephants[i] += random_num();
  }

  // print the number of peanuts for each elephant
  for (int i = 0; i < ELEPHANTS; i++) {
    print_message(("Elephant #%d has %d peanuts\n", i + 1, elephants[i]));
  }

  // calculate the total number of peanuts
  int total_peanuts = 0;
  for (int i = 0; i < ELEPHANTS; i++) {
    total_peanuts += elephants[i];
  }

  // print the total number of peanuts
  print_message(("Total peanuts: %d\n", total_peanuts));

  // calculate the average number of peanuts per elephant
  int average_peanuts = total_peanuts / ELEPHANTS;
  print_message(("Average peanuts per elephant: %d\n", average_peanuts));

  // print a final message
  print_message(("That's all folks!"));

  return 0;
}