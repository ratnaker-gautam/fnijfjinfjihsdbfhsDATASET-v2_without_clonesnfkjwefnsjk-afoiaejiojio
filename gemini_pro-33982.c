//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: irregular
#include "stdio.h"
#include "stdlib.h"
#include "time.h"

struct ship {
  int x, y;
  int health;
  int fuel;
  int weapons;
};

struct enemy {
  int x, y;
  int health;
  int weapons;
};

struct planet {
  int x, y;
  int resources;
};

struct universe {
  int width, height;
  struct ship player;
  struct enemy enemies[10];
  struct planet planets[10];
};

void generate_universe(struct universe *universe) {
  universe->width = 100;
  universe->height = 100;

  srand(time(NULL));

  universe->player.x = rand() % universe->width;
  universe->player.y = rand() % universe->height;
  universe->player.health = 100;
  universe->player.fuel = 100;
  universe->player.weapons = 100;

  for (int i = 0; i < 10; i++) {
    universe->enemies[i].x = rand() % universe->width;
    universe->enemies[i].y = rand() % universe->height;
    universe->enemies[i].health = 100;
    universe->enemies[i].weapons = 100;
  }

  for (int i = 0; i < 10; i++) {
    universe->planets[i].x = rand() % universe->width;
    universe->planets[i].y = rand() % universe->height;
    universe->planets[i].resources = 100;
  }
};

void print_universe(struct universe *universe) {
  for (int y = 0; y < universe->height; y++) {
    for (int x = 0; x < universe->width; x++) {
      if (x == universe->player.x && y == universe->player.y) {
        printf("P");
      } else {
        int found = 0;
        for (int i = 0; i < 10; i++) {
          if (x == universe->enemies[i].x && y == universe->enemies[i].y) {
            printf("E");
            found = 1;
            break;
          }
        }
        if (!found) {
          for (int i = 0; i < 10; i++) {
            if (x == universe->planets[i].x && y == universe->planets[i].y) {
              printf("W");
              found = 1;
              break;
            }
          }
        }
        if (!found) {
          printf(".");
        }
      }
    }
    printf("\n");
  }
}

void move_player(struct universe *universe, int dx, int dy) {
  universe->player.x += dx;
  universe->player.y += dy;

  if (universe->player.x < 0) {
    universe->player.x = universe->width - 1;
  } else if (universe->player.x >= universe->width) {
    universe->player.x = 0;
  }

  if (universe->player.y < 0) {
    universe->player.y = universe->height - 1;
  } else if (universe->player.y >= universe->height) {
    universe->player.y = 0;
  }
}

int main() {
  struct universe universe;
  generate_universe(&universe);

  while (1) {
    print_universe(&universe);

    char input;
    scanf(" %c", &input);

    switch (input) {
      case 'w':
        move_player(&universe, 0, -1);
        break;
      case 'a':
        move_player(&universe, -1, 0);
        break;
      case 's':
        move_player(&universe, 0, 1);
        break;
      case 'd':
        move_player(&universe, 1, 0);
        break;
      case 'q':
        return 0;
    }
  }

  return 0;
}