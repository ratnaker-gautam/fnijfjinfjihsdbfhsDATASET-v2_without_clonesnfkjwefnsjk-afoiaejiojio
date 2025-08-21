//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 20
#define MAX_PHONE_NUMBER_LENGTH 10

// Define a struct to store a person's name and phone number
struct person {
  char name[MAX_NAME_LENGTH];
  char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

// Function to read a person's name and phone number from the user
void get_person_info(struct person *person) {
  printf("Enter your name: ");
  fgets(person->name, MAX_NAME_LENGTH, stdin);
  printf("Enter your phone number: ");
  fgets(person->phone_number, MAX_PHONE_NUMBER_LENGTH, stdin);
}

// Function to print the phone book
void print_phone_book(struct person *phone_book, int num_entries) {
  int i;

  for (i = 0; i < num_entries; i++) {
    printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone_number);
  }
}

int main() {
  // Declare an array to store the phone book entries
  struct person phone_book[10];
  int num_entries = 0;

  // Read the phone book entries from the user
  while (1) {
    struct person person;
    get_person_info(&person);

    // Check if the entry is null
    if (person.name[0] == '\0') {
      break;
    }

    // Add the entry to the phone book
    phone_book[num_entries++] = person;
  }

  // Print the phone book
  print_phone_book(phone_book, num_entries);

  return 0;
}