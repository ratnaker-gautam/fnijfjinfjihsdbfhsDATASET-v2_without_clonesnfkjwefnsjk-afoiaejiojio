//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STARS 100
#define MAX_SIDES 6

typedef struct Ship {
  int x, y, orientation, health;
  char name[20];
} Ship;

Ship fleet[MAX_STARS];

void initialize_fleet() {
  for (int i = 0; i < MAX_STARS; i++) {
    fleet[i].x = -1;
    fleet[i].y = -1;
    fleet[i].orientation = -1;
    fleet[i].health = 100;
  }
}

void place_ship(int x, int y, int orientation, char name[]) {
  fleet[x].x = x;
  fleet[x].y = y;
  fleet[x].orientation = orientation;
  strcpy(fleet[x].name, name);
}

void attack_ship(int x, int y) {
  for (int i = 0; i < MAX_STARS; i++) {
    if (fleet[i].x == x && fleet[i].y == y) {
      fleet[i].health--;
      printf("Boom! You sank %s!\n", fleet[i].name);
      if (fleet[i].health == 0) {
        printf("Game Over!\n");
      }
    }
  }
}

int main() {
  initialize_fleet();
  place_ship(5, 3, 0, "The Death Star");
  place_ship(2, 4, 1, "The Millennium Falcon");
  place_ship(8, 6, 2, "The Enterprise");

  attack_ship(3, 4);
  attack_ship(7, 5);

  return 0;
}