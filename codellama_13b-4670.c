//Code Llama-13B DATASET v1.0 Category: Data structures visualization ; Style: romantic
/*
 * A romantic visualization of data structures in C
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Person {
  char name[50];
  char occupation[50];
  int age;
  char *favorite_color;
};

struct Pet {
  char name[50];
  char species[50];
  int age;
  char *favorite_toy;
};

struct Relationship {
  struct Person person1;
  struct Person person2;
  int type; // 1 for romantic, 2 for platonic
};

void print_person(struct Person *person) {
  printf("Name: %s\n", person->name);
  printf("Occupation: %s\n", person->occupation);
  printf("Age: %d\n", person->age);
  printf("Favorite color: %s\n", person->favorite_color);
}

void print_pet(struct Pet *pet) {
  printf("Name: %s\n", pet->name);
  printf("Species: %s\n", pet->species);
  printf("Age: %d\n", pet->age);
  printf("Favorite toy: %s\n", pet->favorite_toy);
}

void print_relationship(struct Relationship *relationship) {
  printf("Person 1: ");
  print_person(&relationship->person1);
  printf("Person 2: ");
  print_person(&relationship->person2);
  printf("Relationship type: ");
  if (relationship->type == 1) {
    printf("Romantic\n");
  } else {
    printf("Platonic\n");
  }
}

int main() {
  struct Person person1 = {
    .name = "Alice",
    .occupation = "Software Engineer",
    .age = 25,
    .favorite_color = "Red"
  };

  struct Pet pet1 = {
    .name = "Dog",
    .species = "Canine",
    .age = 3,
    .favorite_toy = "Bone"
  };

  struct Relationship relationship1 = {
    .person1 = person1,
    .person2 = person1,
    .type = 1
  };

  printf("Person 1: ");
  print_person(&person1);
  printf("Pet 1: ");
  print_pet(&pet1);
  printf("Relationship 1: ");
  print_relationship(&relationship1);

  return 0;
}