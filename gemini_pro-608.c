//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of entries in the phone book
#define MAX_ENTRIES 100

// Define the structure of a phone book entry
typedef struct {
  char name[50];
  char number[20];
} phone_book_entry;

// Define the phone book array
phone_book_entry phone_book[MAX_ENTRIES];

// Define the main function
int main() {
  // Initialize the phone book with some funny entries
  strcpy(phone_book[0].name, "Mr. Bean");
  strcpy(phone_book[0].number, "0123456789");
  strcpy(phone_book[1].name, "Homer Simpson");
  strcpy(phone_book[1].number, "9876543210");
  strcpy(phone_book[2].name, "Patrick Star");
  strcpy(phone_book[2].number, "1234567890");
  strcpy(phone_book[3].name, "Spongebob Squarepants");
  strcpy(phone_book[3].number, "555-1212");
  strcpy(phone_book[4].name, "Scooby-Doo");
  strcpy(phone_book[4].number, "555-1213");

  // Print a welcome message
  printf("Welcome to the funniest phone book ever!\n");

  // Get the user's input
  char input[50];
  printf("Enter a name or number to search for: ");
  gets(input);

  // Search for the entry in the phone book
  int found = 0;
  for (int i = 0; i < MAX_ENTRIES; i++) {
    if (strcmp(phone_book[i].name, input) == 0 || strcmp(phone_book[i].number, input) == 0) {
      // Print the entry's information
      printf("Name: %s\n", phone_book[i].name);
      printf("Number: %s\n", phone_book[i].number);
      found = 1;
      break;
    }
  }

  // Print a message if the entry was not found
  if (!found) {
    printf("Sorry, that entry was not found.\n");
  }

  // Exit the program
  return 0;
}