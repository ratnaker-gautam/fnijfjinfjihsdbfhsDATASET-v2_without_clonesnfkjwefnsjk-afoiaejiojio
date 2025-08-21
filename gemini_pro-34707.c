//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 256

typedef struct {
  char name[MAX_NAME_LENGTH];
  int age;
} Person;

Person *create_person(char *name, int age) {
  Person *person = malloc(sizeof(Person));
  if (person == NULL) {
    fprintf(stderr, "Error: Could not allocate memory for person.\n");
    return NULL;
  }

  strncpy(person->name, name, MAX_NAME_LENGTH);
  person->age = age;

  return person;
}

void destroy_person(Person *person) {
  free(person);
}

int main() {
  // Create a person with a valid name and age.
  Person *valid_person = create_person("John Doe", 30);
  if (valid_person == NULL) {
    return EXIT_FAILURE;
  }

  // Create a person with a name that is too long.
  Person *invalid_person = create_person("This is a very long name that is longer than the maximum allowed length.", 40);
  if (invalid_person == NULL) {
    return EXIT_FAILURE;
  }

  // Print the valid person's information.
  printf("Valid person: %s, %d\n", valid_person->name, valid_person->age);

  // Print the invalid person's information.
  printf("Invalid person: %s, %d\n", invalid_person->name, invalid_person->age);

  // Destroy the valid person.
  destroy_person(valid_person);

  // Destroy the invalid person.
  destroy_person(invalid_person);

  return EXIT_SUCCESS;
}