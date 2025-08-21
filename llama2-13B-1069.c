//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_PHONE_NUMBER_LENGTH 10

// Structure to hold a person's name and phone number
struct person {
  char name[MAX_NAME_LENGTH];
  char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

// Function to read in a person's name and phone number
void get_person_info(struct person *person) {
  printf("What is thy name, good sir/madam? ");
  scanf("%19s", person->name);
  printf("And what be thy phone number? ");
  scanf("%9s", person->phone_number);
}

// Function to print out the phone book
void print_phone_book(struct person *people) {
  int i;
  for (i = 0; i < 10; i++) {
    printf("In the land of %s, thou shalt find the noble %s at %s\n",
           people[i].name, people[i].name, people[i].phone_number);
  }
}

// Function to add a new person to the phone book
void add_person(struct person *people, int num_people) {
  int i;
  for (i = 0; i < num_people; i++) {
    if (strcmp(people[i].name, "") == 0) {
      break;
    }
  }
  if (i == num_people) {
    printf("The phone book be full, thou must choose a new name! ");
    scanf("%19s", people[i].name);
    scanf("%9s", people[i].phone_number);
    printf("Thy name and phone number be added to the book.\n");
  }
}

int main() {
  int num_people = 10;
  struct person people[num_people];

  // Initialize the phone book with empty strings
  for (int i = 0; i < num_people; i++) {
    people[i].name[0] = '\0';
    people[i].phone_number[0] = '\0';
  }

  // Ask the user for the names and phone numbers of 10 people
  for (int i = 0; i < num_people; i++) {
    get_person_info(&people[i]);
  }

  // Print out the phone book
  print_phone_book(people);

  // Add a new person to the phone book
  add_person(people, num_people);

  return 0;
}