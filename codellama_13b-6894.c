//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_QUESTIONS 10
#define MAX_ANSWER_LENGTH 100

typedef struct {
  char symbol[MAX_ANSWER_LENGTH];
  char name[MAX_ANSWER_LENGTH];
  int atomic_number;
  int group;
  int period;
} Element;

Element elements[MAX_ELEMENTS];

void print_element(Element element) {
  printf("%s (%s), atomic number: %d, group: %d, period: %d\n",
         element.symbol, element.name, element.atomic_number, element.group, element.period);
}

void shuffle_elements() {
  for (int i = 0; i < MAX_ELEMENTS; i++) {
    int j = rand() % MAX_ELEMENTS;
    Element temp = elements[i];
    elements[i] = elements[j];
    elements[j] = temp;
  }
}

void generate_questions() {
  int i = 0;
  while (i < MAX_QUESTIONS) {
    int element_index = rand() % MAX_ELEMENTS;
    Element element = elements[element_index];
    if (element.period == 1 || element.period == 2) {
      printf("What is the symbol of the %s element? ", element.name);
      char answer[MAX_ANSWER_LENGTH];
      scanf("%s", answer);
      if (strcmp(element.symbol, answer) == 0) {
        printf("Correct!\n");
        i++;
      } else {
        printf("Incorrect. The correct answer is %s.\n", element.symbol);
      }
    }
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < MAX_ELEMENTS; i++) {
    elements[i].atomic_number = i + 1;
    elements[i].period = i / 18 + 1;
    elements[i].group = i % 18 + 1;
  }

  shuffle_elements();
  generate_questions();

  return 0;
}