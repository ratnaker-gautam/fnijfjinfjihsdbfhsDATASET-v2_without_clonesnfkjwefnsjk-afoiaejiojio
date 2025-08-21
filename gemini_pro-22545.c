//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  // The name of the tavern
  char name[256];

  // The number of patrons currently in the tavern
  int numPatrons;

  // The average number of patrons in the tavern over the past week
  double avgPatrons;

  // The number of drinks sold in the tavern over the past week
  int numDrinksSold;

  // The average number of drinks sold in the tavern over the past week
  double avgDrinksSold;
} Tavern;

// Compares two taverns based on the number of patrons
int compareTavernsByPatrons(const void *a, const void *b) {
  const Tavern *tavern1 = (const Tavern *)a;
  const Tavern *tavern2 = (const Tavern *)b;

  return tavern2->numPatrons - tavern1->numPatrons;
}

// Compares two taverns based on the average number of patrons
int compareTavernsByAvgPatrons(const void *a, const void *b) {
  const Tavern *tavern1 = (const Tavern *)a;
  const Tavern *tavern2 = (const Tavern *)b;

  return tavern2->avgPatrons - tavern1->avgPatrons;
}

// Compares two taverns based on the number of drinks sold
int compareTavernsByDrinksSold(const void *a, const void *b) {
  const Tavern *tavern1 = (const Tavern *)a;
  const Tavern *tavern2 = (const Tavern *)b;

  return tavern2->numDrinksSold - tavern1->numDrinksSold;
}

// Compares two taverns based on the average number of drinks sold
int compareTavernsByAvgDrinksSold(const void *a, const void *b) {
  const Tavern *tavern1 = (const Tavern *)a;
  const Tavern *tavern2 = (const Tavern *)b;

  return tavern2->avgDrinksSold - tavern1->avgDrinksSold;
}

int main() {
  // Initialize an array of taverns
  Tavern taverns[] = {
    { "The Prancing Pony", 100, 125.0, 500, 550.0 },
    { "The Green Dragon", 150, 175.0, 600, 650.0 },
    { "The Hog's Head", 200, 225.0, 700, 750.0 },
    { "The Leaky Cauldron", 250, 275.0, 800, 850.0 },
    { "The Three Broomsticks", 300, 325.0, 900, 950.0 },
  };

  // Sort the taverns by the number of patrons
  qsort(taverns, sizeof(taverns) / sizeof(Tavern), sizeof(Tavern),
        compareTavernsByPatrons);

  // Print the taverns sorted by the number of patrons
  printf("Taverns sorted by the number of patrons:\n");
  for (int i = 0; i < sizeof(taverns) / sizeof(Tavern); i++) {
    printf("%s: %d patrons\n", taverns[i].name, taverns[i].numPatrons);
  }

  // Sort the taverns by the average number of patrons
  qsort(taverns, sizeof(taverns) / sizeof(Tavern), sizeof(Tavern),
        compareTavernsByAvgPatrons);

  // Print the taverns sorted by the average number of patrons
  printf("\nTaverns sorted by the average number of patrons:\n");
  for (int i = 0; i < sizeof(taverns) / sizeof(Tavern); i++) {
    printf("%s: %.1f average patrons\n", taverns[i].name, taverns[i].avgPatrons);
  }

  // Sort the taverns by the number of drinks sold
  qsort(taverns, sizeof(taverns) / sizeof(Tavern), sizeof(Tavern),
        compareTavernsByDrinksSold);

  // Print the taverns sorted by the number of drinks sold
  printf("\nTaverns sorted by the number of drinks sold:\n");
  for (int i = 0; i < sizeof(taverns) / sizeof(Tavern); i++) {
    printf("%s: %d drinks sold\n", taverns[i].name, taverns[i].numDrinksSold);
  }

  // Sort the taverns by the average number of drinks sold
  qsort(taverns, sizeof(taverns) / sizeof(Tavern), sizeof(Tavern),
        compareTavernsByAvgDrinksSold);

  // Print the taverns sorted by the average number of drinks sold
  printf("\nTaverns sorted by the average number of drinks sold:\n");
  for (int i = 0; i < sizeof(taverns) / sizeof(Tavern); i++) {
    printf("%s: %.1f average drinks sold\n", taverns[i].name,
           taverns[i].avgDrinksSold);
  }

  return 0;
}