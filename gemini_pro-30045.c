//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Donald Knuth
// A roguelike game in the style of Donald Knuth

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
  int x, y;
  char c;
} Entity;

typedef struct {
  Entity player;
  Entity *entities;
  int num_entities;
} World;

World world;

void world_init() {
  srand(time(NULL));

  world.player.x = WIDTH / 2;
  world.player.y = HEIGHT / 2;
  world.player.c = '@';

  world.entities = malloc(sizeof(Entity) * 100);
  world.num_entities = 0;
}

void world_free() {
  free(world.entities);
}

void world_add_entity(Entity entity) {
  world.entities[world.num_entities] = entity;
  world.num_entities++;
}

void world_generate() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (i == 0 || i == WIDTH - 1 || j == 0 || j == HEIGHT - 1) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }

  for (int i = 0; i < 10; i++) {
    Entity entity;
    entity.x = rand() % (WIDTH - 2) + 1;
    entity.y = rand() % (HEIGHT - 2) + 1;
    entity.c = 'm';
    world_add_entity(entity);
  }
}

void world_draw() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int found = 0;
      for (int k = 0; k < world.num_entities; k++) {
        if (world.entities[k].x == i && world.entities[k].y == j) {
          printf("%c", world.entities[k].c);
          found = 1;
          break;
        }
      }
      if (!found) {
        printf(".");
      }
    }
    printf("\n");
  }
}

void world_update() {
  for (int i = 0; i < world.num_entities; i++) {
    Entity *entity = &world.entities[i];

    switch (entity->c) {
      case 'm':
        entity->x += rand() % 3 - 1;
        entity->y += rand() % 3 - 1;
        break;
    }
  }
}

void game_loop() {
  while (1) {
    world_draw();
    world_update();
  }
}

int main() {
  world_init();
  world_generate();
  game_loop();
  world_free();
  return 0;
}