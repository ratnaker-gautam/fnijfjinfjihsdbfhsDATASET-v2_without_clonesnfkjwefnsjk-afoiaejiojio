//Code Llama-13B DATASET v1.0 Category: Data mining ; Style: puzzling
// Data Mining Puzzle

#include <stdio.h>
#include <stdlib.h>

// Define a structure to store the data
typedef struct {
  int id;
  int age;
  char gender;
  char occupation[50];
} Person;

// Define an array to store the data
Person people[100];

// Define a function to populate the data
void populateData() {
  // Initialize the data
  for (int i = 0; i < 100; i++) {
    people[i].id = i;
    people[i].age = rand() % 100 + 1;
    people[i].gender = rand() % 2 ? 'M' : 'F';
    strcpy(people[i].occupation, "Programmer");
  }
}

// Define a function to print the data
void printData() {
  // Print the data
  for (int i = 0; i < 100; i++) {
    printf("Person %d: Age: %d, Gender: %c, Occupation: %s\n", people[i].id, people[i].age, people[i].gender, people[i].occupation);
  }
}

// Define a function to find the oldest person
void findOldestPerson() {
  // Initialize the oldest person as the first person in the array
  Person oldestPerson = people[0];

  // Find the oldest person
  for (int i = 1; i < 100; i++) {
    if (people[i].age > oldestPerson.age) {
      oldestPerson = people[i];
    }
  }

  // Print the oldest person
  printf("The oldest person is Person %d with an age of %d\n", oldestPerson.id, oldestPerson.age);
}

// Define a function to find the youngest person
void findYoungestPerson() {
  // Initialize the youngest person as the first person in the array
  Person youngestPerson = people[0];

  // Find the youngest person
  for (int i = 1; i < 100; i++) {
    if (people[i].age < youngestPerson.age) {
      youngestPerson = people[i];
    }
  }

  // Print the youngest person
  printf("The youngest person is Person %d with an age of %d\n", youngestPerson.id, youngestPerson.age);
}

// Define a function to find the person with the longest occupation
void findLongestOccupation() {
  // Initialize the longest occupation as the first person in the array
  Person longestOccupation = people[0];

  // Find the longest occupation
  for (int i = 1; i < 100; i++) {
    if (strlen(people[i].occupation) > strlen(longestOccupation.occupation)) {
      longestOccupation = people[i];
    }
  }

  // Print the longest occupation
  printf("The person with the longest occupation is Person %d with an occupation of %s\n", longestOccupation.id, longestOccupation.occupation);
}

// Main function
int main() {
  // Populate the data
  populateData();

  // Print the data
  printData();

  // Find the oldest person
  findOldestPerson();

  // Find the youngest person
  findYoungestPerson();

  // Find the person with the longest occupation
  findLongestOccupation();

  return 0;
}