//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int id;
  char *name;
  int age;
} Person;

typedef struct {
  int id;
  int offset;
} IndexEntry;

int main() {
  // Create a database of people
  Person people[] = {
    {1, "Alice", 20},
    {2, "Bob", 30},
    {3, "Carol", 40},
    {4, "Dave", 50},
    {5, "Eve", 60},
  };

  // Create an index on the name field
  IndexEntry index[sizeof(people) / sizeof(Person)];
  for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
    index[i].id = people[i].id;
    index[i].offset = i * sizeof(Person);
  }

  // Sort the index by name
  qsort(index, sizeof(index) / sizeof(IndexEntry), sizeof(IndexEntry),
        (int (*)(const void *, const void *))strcmp);

  // Search for a person by name
  char *name = "Carol";
  int offset = -1;
  for (int i = 0; i < sizeof(index) / sizeof(IndexEntry); i++) {
    if (strcmp(people[index[i].offset / sizeof(Person)].name, name) == 0) {
      offset = index[i].offset;
      break;
    }
  }

  // If the person was found, print their information
  if (offset != -1) {
    Person person = people[offset / sizeof(Person)];
    printf("Person found: %d, %s, %d\n", person.id, person.name, person.age);
  } else {
    printf("Person not found\n");
  }

  return 0;
}