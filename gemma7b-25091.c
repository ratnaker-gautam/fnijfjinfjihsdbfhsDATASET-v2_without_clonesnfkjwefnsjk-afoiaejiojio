//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 20

typedef struct room {
  char name[20];
  struct room *next;
  struct item *items;
} room;

typedef struct item {
  char name[20];
  int quantity;
  struct item *next;
} item;

room *create_room(char *name) {
  room *new_room = malloc(sizeof(room));
  strcpy(new_room->name, name);
  new_room->next = NULL;
  new_room->items = NULL;
  return new_room;
}

item *create_item(char *name, int quantity) {
  item *new_item = malloc(sizeof(item));
  strcpy(new_item->name, name);
  new_item->quantity = quantity;
  new_item->next = NULL;
  return new_item;
}

void traverse_rooms(room *current_room) {
  while (current_room) {
    printf("%s\n", current_room->name);
    traverse_items(current_room->items);
    current_room = current_room->next;
  }
}

void traverse_items(item *current_item) {
  while (current_item) {
    printf("%s (%d)\n", current_item->name, current_item->quantity);
    current_item = current_item->next;
  }
}

int main() {
  room *start_room = create_room("The Bridge");
  room *end_room = create_room("The Treasure");

  item *health_potion = create_item("Health Potion", 5);
  item *sword = create_item("Sword", 1);

  start_room->items = health_potion;
  end_room->items = sword;

  traverse_rooms(start_room);

  return 0;
}