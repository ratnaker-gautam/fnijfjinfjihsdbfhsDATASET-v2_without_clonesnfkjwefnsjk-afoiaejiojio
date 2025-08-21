//GEMINI-pro DATASET v1.0 Category: File handling ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _squire {
  char *name;
  int age;
  char *weapon;
  struct _squire *next;
} squire;

typedef struct _knight {
  char *name;
  int age;
  int strength;
  squire *squires;
  struct _knight *next;
} knight;

knight *create_knight(char *name, int age, int strength) {
  knight *new_knight = malloc(sizeof(knight));
  new_knight->name = malloc(strlen(name) + 1);
  strcpy(new_knight->name, name);
  new_knight->age = age;
  new_knight->strength = strength;
  new_knight->squires = NULL;
  new_knight->next = NULL;
  return new_knight;
}

squire *create_squire(char *name, int age, char *weapon) {
  squire *new_squire = malloc(sizeof(squire));
  new_squire->name = malloc(strlen(name) + 1);
  strcpy(new_squire->name, name);
  new_squire->age = age;
  new_squire->weapon = malloc(strlen(weapon) + 1);
  strcpy(new_squire->weapon, weapon);
  new_squire->next = NULL;
  return new_squire;
}

void add_squire(knight *knight, squire *squire) {
  if (knight->squires == NULL) {
    knight->squires = squire;
  } else {
    squire->next = knight->squires;
    knight->squires = squire;
  }
}

void print_knight(knight *knight) {
  printf("Name: %s\n", knight->name);
  printf("Age: %d\n", knight->age);
  printf("Strength: %d\n", knight->strength);
  printf("Squires:\n");
  squire *squire = knight->squires;
  while (squire != NULL) {
    printf("  %s (%d, %s)\n", squire->name, squire->age, squire->weapon);
    squire = squire->next;
  }
}

int main() {
  knight *lancelot = create_knight("Lancelot", 25, 100);
  squire *galahad = create_squire("Galahad", 15, "Sword");
  squire *percival = create_squire("Percival", 17, "Lance");
  squire *bors = create_squire("Bors", 19, "Axe");
  add_squire(lancelot, galahad);
  add_squire(lancelot, percival);
  add_squire(lancelot, bors);
  print_knight(lancelot);
  return 0;
}