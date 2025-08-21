//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAMES 10
#define MAX_NAME_LEN 50

typedef struct {
  char name[MAX_NAME_LEN];
  int age;
} Serf;

void swapSerfs(Serf* a, Serf* b) {
  Serf temp = *a;
  *a = *b;
  *b = temp;
}

void printSerfs(Serf* serfs, int numSerfs) {
  for (int i = 0; i < numSerfs; i++) {
    printf("%s, %d years of age\n", serfs[i].name, serfs[i].age);
  }
}

int compareSerfs(const Serf* a, const Serf* b) {
  return strcmp(a->name, b->name);
}

void sortSerfs(Serf* serfs, int numSerfs) {
  for (int i = 0; i < numSerfs - 1; i++) {
    for (int j = i + 1; j < numSerfs; j++) {
      if (compareSerfs(&serfs[i], &serfs[j]) > 0) {
        swapSerfs(&serfs[i], &serfs[j]);
      }
    }
  }
}

int main() {
  Serf serfs[MAX_NAMES] = {
    {"Aelfric", 20},
    {"Beowulf", 30},
    {"Ceolwulf", 40},
    {"Dada", 50},
    {"Eadric", 60},
    {"Feng", 70},
    {"Godric", 80},
    {"Harold", 90},
    {"Ithelred", 100},
    {"Judith", 110},
  };

  int numSerfs = sizeof(serfs) / sizeof(Serf);

  printf("Unsorted serfs:\n");
  printSerfs(serfs, numSerfs);

  sortSerfs(serfs, numSerfs);

  printf("\nSorted serfs:\n");
  printSerfs(serfs, numSerfs);

  return 0;
}