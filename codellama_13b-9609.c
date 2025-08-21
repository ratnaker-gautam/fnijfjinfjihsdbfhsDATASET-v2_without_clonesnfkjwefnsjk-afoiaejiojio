//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: Romeo and Juliet
// A Romeo and Juliet sorting program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 50
#define NUM_ROMEOS 10
#define NUM_JULIETS 10

typedef struct {
  char name[MAX_STR_LEN];
  char last_name[MAX_STR_LEN];
} Romeo;

typedef struct {
  char name[MAX_STR_LEN];
  char last_name[MAX_STR_LEN];
} Juliet;

void print_romeos(Romeo romeos[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%s %s\n", romeos[i].name, romeos[i].last_name);
  }
}

void print_julietts(Juliet julietts[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%s %s\n", julietts[i].name, julietts[i].last_name);
  }
}

int compare_romeos(const void *a, const void *b) {
  Romeo *romeo1 = (Romeo *)a;
  Romeo *romeo2 = (Romeo *)b;
  return strcmp(romeo1->name, romeo2->name);
}

int compare_julietts(const void *a, const void *b) {
  Juliet *juliet1 = (Juliet *)a;
  Juliet *juliet2 = (Juliet *)b;
  return strcmp(juliet1->name, juliet2->name);
}

int main() {
  Romeo romeos[NUM_ROMEOS] = {
    { "Romeo", "Montague" },
    { "Romeo", "Montague" },
    { "Romeo", "Montague" },
    { "Romeo", "Montague" },
    { "Romeo", "Montague" },
    { "Romeo", "Montague" },
    { "Romeo", "Montague" },
    { "Romeo", "Montague" },
    { "Romeo", "Montague" },
    { "Romeo", "Montague" }
  };

  Juliet julietts[NUM_JULIETS] = {
    { "Juliet", "Capulet" },
    { "Juliet", "Capulet" },
    { "Juliet", "Capulet" },
    { "Juliet", "Capulet" },
    { "Juliet", "Capulet" },
    { "Juliet", "Capulet" },
    { "Juliet", "Capulet" },
    { "Juliet", "Capulet" },
    { "Juliet", "Capulet" },
    { "Juliet", "Capulet" }
  };

  printf("Before sorting:\n");
  print_romeos(romeos, NUM_ROMEOS);
  print_julietts(julietts, NUM_JULIETS);

  qsort(romeos, NUM_ROMEOS, sizeof(Romeo), compare_romeos);
  qsort(julietts, NUM_JULIETS, sizeof(Juliet), compare_julietts);

  printf("\nAfter sorting:\n");
  print_romeos(romeos, NUM_ROMEOS);
  print_julietts(julietts, NUM_JULIETS);

  return 0;
}