//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 10

typedef struct {
  int x, y, width, height;
} Room;

typedef struct {
  char symbol;
  int color;
} Entity;

Room rooms[MAX_ROOMS];
Entity entities[100];
int num_rooms = 0;
int num_entities = 0;

void generate_room(int x, int y, int width, int height) {
  rooms[num_rooms].x = x;
  rooms[num_rooms].y = y;
  rooms[num_rooms].width = width;
  rooms[num_rooms].height = height;
  num_rooms++;
}

void generate_dungeon() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int width = rand() % 10;
    int height = rand() % 10;
    generate_room(x, y, width, height);
  }
}

void generate_entity(char symbol, int color) {
  entities[num_entities].symbol = symbol;
  entities[num_entities].color = color;
  num_entities++;
}

void generate_player() { generate_entity('@', 0x0F); }

void generate_monsters() {
  for (int i = 0; i < 10; i++) { generate_entity('M', 0x0C); }
}

void render_dungeon() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int room_index = -1;
      for (int i = 0; i < num_rooms; i++) {
        if (x >= rooms[i].x && x < rooms[i].x + rooms[i].width &&
            y >= rooms[i].y && y < rooms[i].y + rooms[i].height) {
          room_index = i;
          break;
        }
      }
      if (room_index == -1) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  generate_dungeon();
  generate_player();
  generate_monsters();
  render_dungeon();
  return 0;
}