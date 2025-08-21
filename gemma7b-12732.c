//Gemma-7B DATASET v1.0 Category: Database querying ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_RESULTS 10

typedef struct Person {
  char name[255];
  int age;
  double salary;
} Person;

int main() {

  // Define an array of persons
  Person people[] = {
    {"John Doe", 25, 50000},
    {"Jane Doe", 30, 60000},
    {"Peter Pan", 12, 40000},
    {"Mary Poppins", 20, 30000},
    {"The Wizard of Oz", 40, 70000}
  };

  // Define a query function to find persons by age
  int find_person_by_age(int age) {
    for (int i = 0; i < MAX_RESULTS; i++) {
      if (people[i].age == age) {
        return i;
      }
    }
    return -1;
  }

  // Get the user input
  int user_age;
  printf("Enter your age: ");
  scanf("%d", &user_age);

  // Find the person by age
  int result = find_person_by_age(user_age);

  // Print the results
  if (result != -1) {
    printf("Found person: %s\n", people[result].name);
    printf("Age: %d\n", people[result].age);
    printf("Salary: %.2lf\n", people[result].salary);
  } else {
    printf("No person found.\n");
  }

  return 0;
}