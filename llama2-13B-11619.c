//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

// Function to print a happy message
void print_happy_message(void) {
  printf("WOOHOO! IT'S A BEAUTIFUL DAY IN C-LAND! 😊\n");
}

// Function to print a sad message
void print_sad_message(void) {
  printf("AWWW... I GUESS IT'S NOT SUCH A GOOD DAY AFTER ALL... 😔\n");
}

// Function to generate a random number between 1 and 10
int get_random_number(void) {
  return (rand() % 10) + 1;
}

// Main function
int main(void) {
  // Print a happy message to start
  print_happy_message();

  // Ask the user for their name
  printf("WHAT'S YOUR NAME, MY FRIEND? 🤔\n");
  char name[MAX_LENGTH];
  scanf("%99s", name);

  // Generate a random number between 1 and 10
  int number = get_random_number();

  // Print a message based on the number
  if (number == 1) {
    print_happy_message();
    printf("YOU'RE AWESOME, %s! 😊\n", name);
  } else if (number == 2) {
    print_sad_message();
    printf("OH NOES! YOU'RE NOT SO AWESOME AFTER ALL... 😔\n");
  } else {
    print_happy_message();
    printf("YOU'RE KIND OF AWESOME, %s! 😊\n", name);
  }

  // Wait for the user to press a key
  getch();

  return 0;
}