//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 20
#define MAX_MESSAGE_LEN 100

// Global variables
char name[MAX_NAME_LEN];
char message[MAX_MESSAGE_LEN];
int hearts = 0;

// Function to print a heart
void printHeart() {
  printf("❤️");
  hearts++;
}

// Function to print a message
void printMessage() {
  printf("%s", message);
}

// Function to get a name
void getName() {
  printf("What is your name, my love? ");
  fgets(name, MAX_NAME_LEN, stdin);
}

// Function to get a message
void getMessage() {
  printf("What is your message, my heart? ");
  fgets(message, MAX_MESSAGE_LEN, stdin);
}

int main() {
  // Welcome message
  printf("Welcome to my heart, my love! \n");

  // Get the name
  getName();

  // Get the message
  getMessage();

  // Print the name and message
  printMessage();
  printf("\n");

  // Print hearts based on the number of occurrences of "love" in the message
  int loveCount = 0;
  for (int i = 0; i < strlen(message); i++) {
    if (message[i] == 'l' && message[i + 1] == 'o' && message[i + 2] == 'v') {
      loveCount++;
      printHeart();
    }
  }

  // Print the final message
  printMessage();

  // Ending message
  printf("Forever yours, my love. ❤️\n");

  return 0;
}