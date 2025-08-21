//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 25
#define MAX_PHONE_NUMBER_LENGTH 15

// Declare global variables
char *name;
char *phoneNumber;
int numberOfRecords;

// Function to read name and phone number from user
void getUserInput() {
  printf("Welcome to my love book! \n");
  printf("Please enter your name: ");
  scanf("%24s", name);
  printf("Please enter your phone number: ");
  scanf("%14s", phoneNumber);
}

// Function to display the love book
void displayLoveBook() {
  printf("My Love Book\n");
  printf("================\n");
  printf("Name: %s\n", name);
  printf("Phone Number: %s\n", phoneNumber);
  printf("---------------------------------\n");
}

int main() {
  // Initialize variables
  name = NULL;
  phoneNumber = NULL;
  numberOfRecords = 0;

  // Ask user for input
  getUserInput();

  // Add record to love book
  numberOfRecords++;
  printf("Record %d added to love book\n", numberOfRecords);

  // Display love book
  displayLoveBook();

  // Ask user if they want to add another record
  printf("Do you want to add another record to my love book? (y/n): ");
  char anotherRecord = getchar();
  if (anotherRecord == 'y' || anotherRecord == 'Y') {
    // Ask user for another record
    getUserInput();
  }

  return 0;
}