//LLAMA2-13B DATASET v1.0 Category: Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 100
#define MIN_VALUE 0

// Function to print a happy message
void print_happy_message() {
  printf("WOOHOO! YOU'RE AWESOME! LET'S PARTY! 🎉🎊🎈🎁\n");
}

// Function to generate a random happy thought
void generate_happy_thought() {
  int random_number = rand() % 100;
  char happy_thought[MAX_LENGTH];

  // Create a happy thought based on the random number
  switch (random_number) {
    case 1:
      strcpy(happy_thought, "YOU'RE AMAZING!");
      break;
    case 2:
      strcpy(happy_thought, "YOU'RE THE BEST!");
      break;
    case 3:
      strcpy(happy_thought, "YOU'RE SO COOL!");
      break;
    case 4:
      strcpy(happy_thought, "YOU'RE THE SMARTEST PERSON IN THE ROOM!");
      break;
    case 5:
      strcpy(happy_thought, "YOU'RE THE MOST AMAZING PERSON I KNOW!");
      break;
    default:
      strcpy(happy_thought, "WOW, YOU'RE AWESOME!");
      break;
  }

  // Print the happy thought
  printf("%s\n", happy_thought);
}

int main() {
  // Call the print_happy_message function
  print_happy_message();

  // Call the generate_happy_thought function
  generate_happy_thought();

  return 0;
}