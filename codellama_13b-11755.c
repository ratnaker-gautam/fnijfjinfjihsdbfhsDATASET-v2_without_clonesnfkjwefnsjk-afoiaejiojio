//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: irregular
// Irregular C Database Querying Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_AGE_LEN 5

typedef struct {
  char name[MAX_NAME_LEN];
  int age;
} Person;

int main() {
  // Create a person array
  Person people[5];

  // Set the values for the first person
  strcpy(people[0].name, "John");
  people[0].age = 30;

  // Set the values for the second person
  strcpy(people[1].name, "Jane");
  people[1].age = 25;

  // Set the values for the third person
  strcpy(people[2].name, "Bob");
  people[2].age = 40;

  // Set the values for the fourth person
  strcpy(people[3].name, "Alice");
  people[3].age = 35;

  // Set the values for the fifth person
  strcpy(people[4].name, "Eve");
  people[4].age = 20;

  // Print the names and ages of all people
  for (int i = 0; i < 5; i++) {
    printf("Name: %s\n", people[i].name);
    printf("Age: %d\n", people[i].age);
  }

  // Query the database for people with the name "John"
  for (int i = 0; i < 5; i++) {
    if (strcmp(people[i].name, "John") == 0) {
      printf("Name: %s\n", people[i].name);
      printf("Age: %d\n", people[i].age);
    }
  }

  // Query the database for people with the age 30
  for (int i = 0; i < 5; i++) {
    if (people[i].age == 30) {
      printf("Name: %s\n", people[i].name);
      printf("Age: %d\n", people[i].age);
    }
  }

  // Query the database for people with the age 20-30
  for (int i = 0; i < 5; i++) {
    if (people[i].age >= 20 && people[i].age <= 30) {
      printf("Name: %s\n", people[i].name);
      printf("Age: %d\n", people[i].age);
    }
  }

  return 0;
}