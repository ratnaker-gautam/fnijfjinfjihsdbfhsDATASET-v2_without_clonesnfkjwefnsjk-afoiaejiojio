//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the Romeo and Juliet types
typedef struct {
  char *name;
  int age;
  int wealth;
} Romeo;

typedef struct {
  char *name;
  int age;
  int beauty;
} Juliet;

// Define the comparison functions
int compareRomeoAge(const void *a, const void *b) {
  const Romeo *romeo1 = a;
  const Romeo *romeo2 = b;
  return romeo1->age - romeo2->age;
}

int compareJulietBeauty(const void *a, const void *b) {
  const Juliet *juliet1 = a;
  const Juliet *juliet2 = b;
  return juliet1->beauty - juliet2->beauty;
}

// Define the main function
int main() {
  // Create an array of Romeos
  Romeo romeos[] = {
    {"Romeo Montague", 16, 10000},
    {"Tybalt Capulet", 18, 5000},
    {"Mercutio Escalus", 20, 2000},
    {"Benvolio Montague", 17, 3000},
    {"Paris Capulet", 22, 15000},
  };

  // Create an array of Juliets
  Juliet juliets[] = {
    {"Juliet Capulet", 14, 10000},
    {"Rosaline Montague", 16, 5000},
    {"Portia Escalus", 18, 2000},
    {"Nerissa Montague", 17, 3000},
    {"Bianca Capulet", 15, 15000},
  };

  // Sort the Romeos by age
  qsort(romeos, sizeof(romeos) / sizeof(Romeo), sizeof(Romeo), compareRomeoAge);

  // Sort the Juliets by beauty
  qsort(juliets, sizeof(juliets) / sizeof(Juliet), sizeof(Juliet), compareJulietBeauty);

  // Find the perfect match for Romeo
  Romeo *perfectRomeo = NULL;
  for (int i = 0; i < sizeof(romeos) / sizeof(Romeo); i++) {
    if (romeos[i].age >= juliets[0].age && romeos[i].wealth >= juliets[0].beauty) {
      perfectRomeo = &romeos[i];
      break;
    }
  }

  // Find the perfect match for Juliet
  Juliet *perfectJuliet = NULL;
  for (int i = 0; i < sizeof(juliets) / sizeof(Juliet); i++) {
    if (juliets[i].age <= perfectRomeo->age && juliets[i].beauty <= perfectRomeo->wealth) {
      perfectJuliet = &juliets[i];
      break;
    }
  }

  // Print the perfect match
  if (perfectRomeo != NULL && perfectJuliet != NULL) {
    printf("Romeo Montague and Juliet Capulet are a perfect match!\n");
  } else {
    printf("No perfect match found.\n");
  }

  return 0;
}