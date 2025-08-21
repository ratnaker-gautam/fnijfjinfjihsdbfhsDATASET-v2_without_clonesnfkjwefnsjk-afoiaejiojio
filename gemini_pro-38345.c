//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *name;
  int age;
  char *occupation;
} person;

int main(void) {
  person people[] = {
    { "Alice", 25, "Software Engineer" },
    { "Bob", 30, "Doctor" },
    { "Charlie", 28, "Lawyer" },
  };

  // Print out the names of all people who are over 28.
  for (int i = 0; i < sizeof(people) / sizeof(person); i++) {
    if (people[i].age > 28) {
      printf("%s\n", people[i].name);
    }
  }

  // Find the oldest person.
  int oldest_age = 0;
  char *oldest_name = NULL;
  for (int i = 0; i < sizeof(people) / sizeof(person); i++) {
    if (people[i].age > oldest_age) {
      oldest_age = people[i].age;
      oldest_name = people[i].name;
    }
  }

  // Print out the name and age of the oldest person.
  printf("The oldest person is %s, who is %d years old.\n", oldest_name, oldest_age);

  // Find the most common occupation.
  char *most_common_occupation = NULL;
  int max_count = 0;
  for (int i = 0; i < sizeof(people) / sizeof(person); i++) {
    int count = 0;
    for (int j = 0; j < sizeof(people) / sizeof(person); j++) {
      if (strcmp(people[i].occupation, people[j].occupation) == 0) {
        count++;
      }
    }
    if (count > max_count) {
      max_count = count;
      most_common_occupation = people[i].occupation;
    }
  }

  // Print out the most common occupation.
  printf("The most common occupation is %s.\n", most_common_occupation);

  return 0;
}