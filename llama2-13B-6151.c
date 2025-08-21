//LLAMA2-13B DATASET v1.0 Category: Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

int main() {
  // Initialize variables
  int joy = 0;
  int happiness = 0;
  char name[MAX_LENGTH];
  char message[MAX_LENGTH];

  // Ask the user for their name and a message
  printf("Hello there! What's your name? ");
  fgets(name, MAX_LENGTH, stdin);
  printf("What's your message? ");
  fgets(message, MAX_LENGTH, stdin);

  // Calculate the happiness level based on the user's name and message
  happiness = calculate_happiness(name, message);

  // Print the happiness level
  printf("You have a happiness level of %d! \n", happiness);

  // Add some random joy to the happiness level
  joy = (rand() % 100) + 1;
  happiness += joy;

  // Print the final happiness level
  printf("Your final happiness level is %d! \n", happiness);

  // Game over!
  printf("Thanks for playing! Have a super duper fantastic day! 😊\n");

  return 0;
}

// Calculate the happiness level based on the user's name and message
int calculate_happiness(char *name, char *message) {
  int happiness = 0;

  // Check for positive words in the name
  if (strstr(name, "sunshine") != NULL) {
    happiness += 10;
  }
  if (strstr(name, "rainbow") != NULL) {
    happiness += 5;
  }

  // Check for positive words in the message
  if (strstr(message, "love") != NULL) {
    happiness += 15;
  }
  if (strstr(message, "smile") != NULL) {
    happiness += 5;
  }

  // Check for negative words in the name
  if (strstr(name, "sadness") != NULL) {
    happiness -= 5;
  }
  if (strstr(name, "pain") != NULL) {
    happiness -= 10;
  }

  // Check for negative words in the message
  if (strstr(message, "hate") != NULL) {
    happiness -= 15;
  }
  if (strstr(message, "cry") != NULL) {
    happiness -= 5;
  }

  return happiness;
}