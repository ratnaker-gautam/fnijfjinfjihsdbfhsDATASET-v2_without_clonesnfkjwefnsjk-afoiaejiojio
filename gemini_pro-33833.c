//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 10

typedef struct {
  int id;
  char name[20];
  int age;
} person;

person people[MAX_ROWS];
int num_people = 0;

void add_person(person p) {
  if (num_people < MAX_ROWS) {
    people[num_people] = p;
    num_people++;
  } else {
    printf("Error: database is full\n");
  }
}

void print_people() {
  for (int i = 0; i < num_people; i++) {
    printf("%d %s %d\n", people[i].id, people[i].name, people[i].age);
  }
}

void search_by_id(int id) {
  for (int i = 0; i < num_people; i++) {
    if (people[i].id == id) {
      printf("Found person with id %d: %s, %d\n", id, people[i].name, people[i].age);
      return;
    }
  }
  printf("Error: person with id %d not found\n", id);
}

void search_by_name(char *name) {
  for (int i = 0; i < num_people; i++) {
    if (strcmp(people[i].name, name) == 0) {
      printf("Found person with name %s: %d, %d\n", name, people[i].id, people[i].age);
      return;
    }
  }
  printf("Error: person with name %s not found\n", name);
}

void delete_by_id(int id) {
  for (int i = 0; i < num_people; i++) {
    if (people[i].id == id) {
      for (int j = i + 1; j < num_people; j++) {
        people[j - 1] = people[j];
      }
      num_people--;
      printf("Deleted person with id %d\n", id);
      return;
    }
  }
  printf("Error: person with id %d not found\n", id);
}

int main() {
  // Add some people to the database
  person p1 = {1, "John", 20};
  add_person(p1);
  person p2 = {2, "Mary", 25};
  add_person(p2);
  person p3 = {3, "Bob", 30};
  add_person(p3);

  // Print the people in the database
  printf("People in the database:\n");
  print_people();

  // Search for a person by id
  int id = 2;
  search_by_id(id);

  // Search for a person by name
  char *name = "Bob";
  search_by_name(name);

  // Delete a person by id
  id = 3;
  delete_by_id(id);

  // Print the people in the database after deletion
  printf("People in the database after deletion:\n");
  print_people();

  return 0;
}