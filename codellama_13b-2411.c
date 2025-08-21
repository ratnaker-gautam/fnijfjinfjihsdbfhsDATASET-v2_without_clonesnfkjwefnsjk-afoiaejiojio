//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 20

typedef struct {
  int x, y;
} Room;

typedef struct {
  char name[20];
  int value;
} Item;

void generate_rooms(Room rooms[MAX_ROOMS]) {
  int i;
  for (i = 0; i < MAX_ROOMS; i++) {
    rooms[i].x = rand() % 10;
    rooms[i].y = rand() % 10;
  }
}

void generate_items(Item items[MAX_ITEMS]) {
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    strcpy(items[i].name, "item");
    items[i].value = rand() % 10;
  }
}

void display_rooms(Room rooms[MAX_ROOMS]) {
  int i;
  for (i = 0; i < MAX_ROOMS; i++) {
    printf("Room %d: (%d, %d)\n", i, rooms[i].x, rooms[i].y);
  }
}

void display_items(Item items[MAX_ITEMS]) {
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    printf("Item %d: %s (%d)\n", i, items[i].name, items[i].value);
  }
}

int main() {
  srand(time(NULL));

  Room rooms[MAX_ROOMS];
  generate_rooms(rooms);
  display_rooms(rooms);

  Item items[MAX_ITEMS];
  generate_items(items);
  display_items(items);

  return 0;
}