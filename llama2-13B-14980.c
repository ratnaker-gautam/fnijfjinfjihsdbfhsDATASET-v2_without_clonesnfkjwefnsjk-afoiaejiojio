//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_LOVE_MESSAGE_LENGTH 100

// Declare global variables
char *name;
char *loveMessage;
int nameLength;
int loveMessageLength;

// Function to get name and love message from user
void getNameAndLoveMessage() {
  printf("What is your name? ");
  scanf("%19s", name);
  printf("What is your love message? ");
  scanf("%99s", loveMessage);
}

// Function to print name and love message with a heart
void printNameAndLoveMessage() {
  printf(" %-20s %s\n", name, loveMessage);
}

// Function to print name and love message with a heart and a rose
void printNameAndLoveMessageWithRose() {
  printf(" %-20s %s\n", name, loveMessage);
  printf("  💔 %s\n", loveMessage);
}

// Function to print name and love message with a heart, a rose, and a kiss
void printNameAndLoveMessageWithKiss() {
  printf(" %-20s %s\n", name, loveMessage);
  printf("  💔 %s\n", loveMessage);
  printf("   💋\n");
}

// Main function
int main() {
  // Get name and love message from user
  getNameAndLoveMessage();

  // Print name and love message with a heart
  printNameAndLoveMessage();

  // Print name and love message with a heart and a rose
  printNameAndLoveMessageWithRose();

  // Print name and love message with a heart, a rose, and a kiss
  printNameAndLoveMessageWithKiss();

  return 0;
}