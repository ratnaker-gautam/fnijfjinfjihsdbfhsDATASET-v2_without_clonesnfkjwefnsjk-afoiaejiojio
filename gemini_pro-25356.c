//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *name;
  int age;
} person_t;

person_t *create_person(const char *name, int age) {
  person_t *person = malloc(sizeof(person_t));
  if (person == NULL) {
    return NULL;
  }
  person->name = strdup(name);
  if (person->name == NULL) {
    free(person);
    return NULL;
  }
  person->age = age;
  return person;
}

void destroy_person(person_t *person) {
  free(person->name);
  free(person);
}

int main() {
  person_t *alice = create_person("Alice", 25);
  if (alice == NULL) {
    fprintf(stderr, "Error: Failed to create person.\n");
    return EXIT_FAILURE;
  }

  person_t *bob = create_person("Bob", 30);
  if (bob == NULL) {
    fprintf(stderr, "Error: Failed to create person.\n");
    destroy_person(alice);
    return EXIT_FAILURE;
  }

  printf("Alice is %d years old.\n", alice->age);
  printf("Bob is %d years old.\n", bob->age);

  destroy_person(alice);
  destroy_person(bob);

  return EXIT_SUCCESS;
}