//Gemma-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACY_THEORIES 10

typedef struct ConspiracyTheory {
  char *title;
  char *description;
  int active;
} ConspiracyTheory;

ConspiracyTheory theories[MAX_CONSPIRACY_THEORIES];

void initializeTheories() {
  for (int i = 0; i < MAX_CONSPIRACY_THEORIES; i++) {
    theories[i].title = malloc(20);
    theories[i].description = malloc(100);
    theories[i].active = 0;
  }
}

void addTheory(char *title, char *description) {
  for (int i = 0; i < MAX_CONSPIRACY_THEORIES; i++) {
    if (theories[i].active == 0) {
      strcpy(theories[i].title, title);
      strcpy(theories[i].description, description);
      theories[i].active = 1;
      return;
    }
  }

  // If all theories are active, create a new one
  initializeTheories();
  addTheory(title, description);
}

int main() {
  initializeTheories();

  addTheory("The Illuminati Control the World", "The Illuminati is a secret society that controls the world from the shadows.");
  addTheory("The Federal Reserve is a Secret Bank", "The Federal Reserve is a secret bank that prints money and controls the economy.");
  addTheory("The Government is Watching You", "The government is spying on everyone and tracking their movements.");

  for (int i = 0; i < MAX_CONSPIRACY_THEORIES; i++) {
    if (theories[i].active) {
      printf("%s\n", theories[i].title);
      printf("%s\n", theories[i].description);
    }
  }

  return 0;
}