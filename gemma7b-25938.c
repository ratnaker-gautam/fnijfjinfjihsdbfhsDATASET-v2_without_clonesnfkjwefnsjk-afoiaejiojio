//Gemma-7B DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_FLOWERS 10
#define MAX_NUM_WATER 5

typedef struct Flower {
  char name[20];
  int water_amount;
  int bloom_status;
} Flower;

Flower flowers[MAX_NUM_FLOWERS];

void initializeFlowers() {
  for (int i = 0; i < MAX_NUM_FLOWERS; i++) {
    flowers[i].name[0] = '\0';
    flowers[i].water_amount = 0;
    flowers[i].bloom_status = 0;
  }
}

void waterFlowers() {
  for (int i = 0; i < MAX_NUM_FLOWERS; i++) {
    if (flowers[i].water_amount < MAX_NUM_WATER) {
      flowers[i].water_amount++;
    }
  }
}

void bloomFlowers() {
  for (int i = 0; i < MAX_NUM_FLOWERS; i++) {
    if (flowers[i].water_amount >= MAX_NUM_WATER && flowers[i].bloom_status == 0) {
      flowers[i].bloom_status = 1;
    }
  }
}

int main() {
  initializeFlowers();

  // Simulate a few days
  for (int i = 0; i < 5; i++) {
    waterFlowers();
    bloomFlowers();
  }

  // Print the flowers
  for (int i = 0; i < MAX_NUM_FLOWERS; i++) {
    if (flowers[i].bloom_status) {
      printf("%s is blooming!\n", flowers[i].name);
    }
  }

  return 0;
}