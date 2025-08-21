//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

// Declare global variables
int numPeople = 0;
char *names[10];
int ages[10];

// Function to generate random names
void generateNames() {
  int i;
  for (i = 0; i < 10; i++) {
    names[i] = (char *)malloc(MAX_NAME_LEN * sizeof(char));
    srand(time(NULL));
    int len = rand() % MAX_NAME_LEN + 1;
    for (int j = 0; j < len; j++) {
      names[i][j] = 'a' + (rand() % 26);
    }
    names[i][len] = '\0';
  }
}

// Function to print the list of names
void printNames() {
  int i;
  for (i = 0; i < numPeople; i++) {
    printf("%s %d\n", names[i], ages[i]);
  }
}

int main() {
  // Call the function to generate random names
  generateNames();

  // Print the list of names
  printNames();

  // Add some more functions to the program
  void addPerson(char *name, int age) {
    int i;
    for (i = 0; i < numPeople; i++) {
      if (strcmp(names[i], name) == 0) {
        ages[i] = age;
        break;
      }
    }
    if (i == numPeople) {
      names[numPeople] = name;
      ages[numPeople] = age;
      numPeople++;
    }
  }

  void removePerson(int index) {
    if (index < numPeople) {
      memmove(names + index, names + index + 1, (numPeople - index - 1) * sizeof(char *));
      memmove(ages + index, ages + index + 1, (numPeople - index - 1) * sizeof(int));
      numPeople--;
    }
  }

  int main() {
    // Call the functions to print the list of names and add a new person
    printNames();
    addPerson("Alice", 25);

    // Remove a person
    removePerson(1);

    // Print the updated list of names
    printNames();

    return 0;
  }
}