//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

typedef struct {
  char symbol[3];
  char name[20];
  int atomic_number;
  float atomic_mass;
} Element;

int main() {
  srand(time(NULL));

  Element elements[MAX_ELEMENTS];

  // Initialize elements
  for (int i = 0; i < MAX_ELEMENTS; i++) {
    elements[i].symbol[0] = i + 1;
    elements[i].name[0] = i + 1;
    elements[i].atomic_number = i + 1;
    elements[i].atomic_mass = (float)i + 1;
  }

  // Shuffle elements
  for (int i = 0; i < MAX_ELEMENTS; i++) {
    int j = rand() % MAX_ELEMENTS;
    Element temp = elements[i];
    elements[i] = elements[j];
    elements[j] = temp;
  }

  // Quiz
  int correct = 0;
  for (int i = 0; i < 10; i++) {
    printf("What is the symbol for element %d? ", i + 1);
    char symbol[3];
    scanf("%s", symbol);
    if (strcmp(symbol, elements[i].symbol) == 0) {
      correct++;
    }
    printf("What is the name for element %d? ", i + 1);
    char name[20];
    scanf("%s", name);
    if (strcmp(name, elements[i].name) == 0) {
      correct++;
    }
    printf("What is the atomic number for element %d? ", i + 1);
    int atomic_number;
    scanf("%d", &atomic_number);
    if (atomic_number == elements[i].atomic_number) {
      correct++;
    }
    printf("What is the atomic mass for element %d? ", i + 1);
    float atomic_mass;
    scanf("%f", &atomic_mass);
    if (atomic_mass == elements[i].atomic_mass) {
      correct++;
    }
  }

  printf("You scored %d out of 40.\n", correct);

  return 0;
}