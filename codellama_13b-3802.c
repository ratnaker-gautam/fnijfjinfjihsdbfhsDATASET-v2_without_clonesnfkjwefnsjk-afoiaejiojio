//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

typedef struct {
  char symbol[3];
  char name[20];
  int atomic_number;
} element_t;

element_t elements[MAX_ELEMENTS];

int main() {
  int i, j;
  int num_questions;
  int correct_answers;

  // Initialize elements array
  for (i = 0; i < MAX_ELEMENTS; i++) {
    elements[i].atomic_number = i + 1;
    sprintf(elements[i].symbol, "%d", elements[i].atomic_number);
    strcpy(elements[i].name, "");
  }

  // Shuffle elements array
  srand(time(NULL));
  for (i = 0; i < MAX_ELEMENTS; i++) {
    j = rand() % MAX_ELEMENTS;
    element_t temp = elements[i];
    elements[i] = elements[j];
    elements[j] = temp;
  }

  // Ask questions
  num_questions = 0;
  correct_answers = 0;
  while (num_questions < MAX_ELEMENTS) {
    printf("Enter the symbol for element %d: ", num_questions + 1);
    char symbol[3];
    scanf("%s", symbol);
    if (strcmp(symbol, elements[num_questions].symbol) == 0) {
      correct_answers++;
    }
    num_questions++;
  }

  // Print results
  printf("You got %d out of %d questions correct.\n", correct_answers, num_questions);

  return 0;
}