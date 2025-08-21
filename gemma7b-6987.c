//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SURVIVORS 10

typedef struct Survivor {
  char name[20];
  int age;
  float health;
} Survivor;

Survivor survivors[MAX_SURVIVORS];

void init_survivors() {
  for (int i = 0; i < MAX_SURVIVORS; i++) {
    survivors[i].name[0] = '\0';
    survivors[i].age = 0;
    survivors[i].health = 0.0f;
  }
}

void simulate_apocalypse() {
  // Randomly kill survivors
  for (int i = 0; i < MAX_SURVIVORS; i++) {
    if (rand() % 10 == 0) {
      survivors[i].health = 0.0f;
    }
  }

  // Simulate resource scarcity
  for (int i = 0; i < MAX_SURVIVORS; i++) {
    if (survivors[i].health > 0.5f) {
      survivors[i].health -= 0.05f;
    }
  }
}

int main() {
  init_survivors();

  // Seed the random number generator
  srand(time(NULL));

  // Simulate the apocalypse
  simulate_apocalypse();

  // Print the survivors
  for (int i = 0; i < MAX_SURVIVORS; i++) {
    if (survivors[i].health > 0.0f) {
      printf("%s is alive, with a health of %.2f\n", survivors[i].name, survivors[i].health);
    } else {
      printf("%s is dead\n", survivors[i].name);
    }
  }

  return 0;
}