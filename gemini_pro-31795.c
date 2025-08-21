//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a knight
typedef struct knight {
  char *name;
  int strength;
  int agility;
  int intelligence;
} knight;

// Define the function to compare two knights
int compare_knights(const void *a, const void *b) {
  const knight *knight1 = (const knight *)a;
  const knight *knight2 = (const knight *)b;

  // Sort by strength first
  if (knight1->strength != knight2->strength) {
    return knight2->strength - knight1->strength;
  }

  // If the strengths are equal, sort by agility
  if (knight1->agility != knight2->agility) {
    return knight2->agility - knight1->agility;
  }

  // If the strengths and agility are equal, sort by intelligence
  return knight2->intelligence - knight1->intelligence;
}

// Define the main function
int main() {
  // Create an array of knights
  knight knights[] = {
    { "Sir Lancelot", 10, 9, 8 },
    { "Sir Gawain", 9, 10, 7 },
    { "Sir Galahad", 8, 8, 10 },
    { "Sir Tristan", 7, 9, 9 },
    { "Sir Percival", 6, 8, 10 },
  };

  // Get the number of knights
  int num_knights = sizeof(knights) / sizeof(knights[0]);

  // Sort the knights
  qsort(knights, num_knights, sizeof(knight), compare_knights);

  // Print the sorted knights
  printf("The knights, sorted by strength, agility, and intelligence, are:\n");
  for (int i = 0; i < num_knights; i++) {
    printf("%s\n", knights[i].name);
  }

  return 0;
}