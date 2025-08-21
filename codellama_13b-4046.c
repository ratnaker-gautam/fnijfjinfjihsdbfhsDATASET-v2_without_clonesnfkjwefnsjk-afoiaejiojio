//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PERIOD 7
#define MAX_GROUP 4
#define MAX_ELEMENTS 118

typedef struct {
  char symbol[3];
  char name[20];
  int atomic_number;
  int period;
  int group;
  int mass;
} Element;

void init_elements(Element *elements);
void print_elements(Element *elements);
void sort_elements(Element *elements);
int compare_elements(const void *a, const void *b);

int main() {
  Element elements[MAX_ELEMENTS];
  init_elements(elements);
  sort_elements(elements);
  print_elements(elements);
  return 0;
}

void init_elements(Element *elements) {
  int i, j;
  for (i = 0; i < MAX_PERIOD; i++) {
    for (j = 0; j < MAX_GROUP; j++) {
      elements[i * MAX_GROUP + j].symbol[0] = 'H' + i;
      elements[i * MAX_GROUP + j].symbol[1] = '0' + j;
      elements[i * MAX_GROUP + j].symbol[2] = '\0';
      elements[i * MAX_GROUP + j].name[0] = 'Hydrogen';
      elements[i * MAX_GROUP + j].name[1] = 'Helium';
      elements[i * MAX_GROUP + j].name[2] = 'Lithium';
      elements[i * MAX_GROUP + j].name[3] = 'Beryllium';
      elements[i * MAX_GROUP + j].name[4] = 'Boron';
      elements[i * MAX_GROUP + j].name[5] = 'Carbon';
      elements[i * MAX_GROUP + j].name[6] = 'Nitrogen';
      elements[i * MAX_GROUP + j].name[7] = 'Oxygen';
      elements[i * MAX_GROUP + j].name[8] = 'Fluorine';
      elements[i * MAX_GROUP + j].name[9] = 'Neon';
      elements[i * MAX_GROUP + j].name[10] = 'Sodium';
      elements[i * MAX_GROUP + j].name[11] = 'Magnesium';
      elements[i * MAX_GROUP + j].name[12] = 'Aluminum';
      elements[i * MAX_GROUP + j].name[13] = 'Silicon';
      elements[i * MAX_GROUP + j].name[14] = 'Phosphorus';
      elements[i * MAX_GROUP + j].name[15] = 'Sulfur';
      elements[i * MAX_GROUP + j].name[16] = 'Chlorine';
      elements[i * MAX_GROUP + j].name[17] = 'Argon';
      elements[i * MAX_GROUP + j].name[18] = 'Potassium';
      elements[i * MAX_GROUP + j].name[19] = 'Calcium';
      elements[i * MAX_GROUP + j].atomic_number = i * MAX_GROUP + j + 1;
      elements[i * MAX_GROUP + j].period = i;
      elements[i * MAX_GROUP + j].group = j;
      elements[i * MAX_GROUP + j].mass = 1 + i * MAX_GROUP + j;
    }
  }
}

void print_elements(Element *elements) {
  int i;
  for (i = 0; i < MAX_ELEMENTS; i++) {
    printf("%s - %s (%d)\n", elements[i].symbol, elements[i].name, elements[i].atomic_number);
  }
}

void sort_elements(Element *elements) {
  qsort(elements, MAX_ELEMENTS, sizeof(Element), compare_elements);
}

int compare_elements(const void *a, const void *b) {
  return ((Element*)a)->atomic_number - ((Element*)b)->atomic_number;
}