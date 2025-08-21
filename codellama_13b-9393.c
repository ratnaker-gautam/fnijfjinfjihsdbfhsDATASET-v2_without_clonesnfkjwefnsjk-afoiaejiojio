//Code Llama-13B DATASET v1.0 Category: Educational ; Style: Cyberpunk
/*
 * A Cyberpunk-style educational example program in C
 */

#include <stdio.h>
#include <stdlib.h>

// A struct to represent a person
typedef struct {
  char name[32];
  int age;
  float height;
  float weight;
} Person;

// A function to print a person's details
void print_person(Person *person) {
  printf("Name: %s\n", person->name);
  printf("Age: %d\n", person->age);
  printf("Height: %f\n", person->height);
  printf("Weight: %f\n", person->weight);
}

int main() {
  // Create an array of 5 people
  Person people[5];

  // Initialize the first person
  strcpy(people[0].name, "John Doe");
  people[0].age = 30;
  people[0].height = 175.5;
  people[0].weight = 70;

  // Initialize the second person
  strcpy(people[1].name, "Jane Doe");
  people[1].age = 25;
  people[1].height = 160;
  people[1].weight = 55;

  // Initialize the third person
  strcpy(people[2].name, "Bob Smith");
  people[2].age = 35;
  people[2].height = 185;
  people[2].weight = 80;

  // Initialize the fourth person
  strcpy(people[3].name, "Alice Johnson");
  people[3].age = 22;
  people[3].height = 165;
  people[3].weight = 60;

  // Initialize the fifth person
  strcpy(people[4].name, "John Johnson");
  people[4].age = 45;
  people[4].height = 190;
  people[4].weight = 90;

  // Print the details of each person
  for (int i = 0; i < 5; i++) {
    print_person(&people[i]);
  }

  return 0;
}