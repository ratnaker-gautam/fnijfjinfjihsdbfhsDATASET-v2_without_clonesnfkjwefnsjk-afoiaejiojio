//Code Llama-13B DATASET v1.0 Category: Searching algorithm ; Style: invasive
/* Invasive Search Algorithm Example Program */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100

typedef struct element {
  int key;
  char value[100];
} element_t;

element_t elements[MAX_ELEMENTS];

void insert(int key, char* value) {
  for (int i = 0; i < MAX_ELEMENTS; i++) {
    if (elements[i].key == key) {
      strcpy(elements[i].value, value);
      return;
    }
  }
  for (int i = 0; i < MAX_ELEMENTS; i++) {
    if (elements[i].key == 0) {
      elements[i].key = key;
      strcpy(elements[i].value, value);
      return;
    }
  }
}

void search(int key) {
  for (int i = 0; i < MAX_ELEMENTS; i++) {
    if (elements[i].key == key) {
      printf("Key found: %d\n", key);
      return;
    }
  }
  printf("Key not found: %d\n", key);
}

int main() {
  insert(1, "apple");
  insert(2, "banana");
  insert(3, "cherry");
  insert(4, "date");
  insert(5, "eggplant");
  insert(6, "fig");
  insert(7, "grape");
  insert(8, "kiwi");
  insert(9, "lemon");
  insert(10, "mango");

  search(1);
  search(5);
  search(9);
  search(11);

  return 0;
}