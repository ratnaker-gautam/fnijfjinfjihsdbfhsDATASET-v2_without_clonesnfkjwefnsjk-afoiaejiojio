//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
  char name[20];
  int age;
  float location_x;
  float location_y;
  float movement_speed;
  int is_active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].name[0] = '\0';
    ghosts[i].age = 0;
    ghosts[i].location_x = 0.0f;
    ghosts[i].location_y = 0.0f;
    ghosts[i].movement_speed = 0.0f;
    ghosts[i].is_active = 0;
  }
}

void activateGhost(int index) {
  ghosts[index].is_active = 1;
}

void moveGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].is_active) {
      ghosts[i].location_x += ghosts[i].movement_speed * time(NULL) / 1000.0f;
      ghosts[i].location_y += ghosts[i].movement_speed * time(NULL) / 1000.0f;
    }
  }
}

void displayGhosts() {
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].is_active) {
      printf("Ghost: %s, Age: %d, Location: (%f, %f), Speed: %.2f\n", ghosts[i].name, ghosts[i].age, ghosts[i].location_x, ghosts[i].location_y, ghosts[i].movement_speed);
    }
  }
}

int main() {
  initializeGhosts();

  activateGhost(2);
  activateGhost(5);

  moveGhosts();

  displayGhosts();

  return 0;
}