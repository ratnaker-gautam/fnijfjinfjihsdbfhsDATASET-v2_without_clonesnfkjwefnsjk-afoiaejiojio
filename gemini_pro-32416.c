//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ROOMS 10
#define MAX_ITEMS 10

typedef struct {
  char *name;
  char *description;
  int n_exits;
  int exits[MAX_ROOMS];
  int n_items;
  int items[MAX_ITEMS];
} Room;

typedef struct {
  char *name;
  char *description;
} Item;

Room rooms[MAX_ROOMS];
Item items[MAX_ITEMS];
int n_rooms = 0;
int n_items = 0;

void add_room(char *name, char *description) {
  rooms[n_rooms].name = strdup(name);
  rooms[n_rooms].description = strdup(description);
  rooms[n_rooms].n_exits = 0;
  rooms[n_rooms].n_items = 0;
  n_rooms++;
}

void add_item(char *name, char *description) {
  items[n_items].name = strdup(name);
  items[n_items].description = strdup(description);
  n_items++;
}

void add_exit(int room1, int room2) {
  rooms[room1].exits[rooms[room1].n_exits++] = room2;
}

void add_item_to_room(int room, int item) {
  rooms[room].items[rooms[room].n_items++] = item;
}

void print_room(int room) {
  printf("%s\n", rooms[room].name);
  printf("%s\n", rooms[room].description);
  if (rooms[room].n_items > 0) {
    printf("Items:\n");
    for (int i = 0; i < rooms[room].n_items; i++) {
      printf("  %s\n", items[rooms[room].items[i]].name);
    }
  }
  if (rooms[room].n_exits > 0) {
    printf("Exits:\n");
    for (int i = 0; i < rooms[room].n_exits; i++) {
      printf("  %s\n", rooms[rooms[room].exits[i]].name);
    }
  }
}

int main() {
  add_room("Start", "You are standing in a small, square room.");
  add_room("North", "You are in a long, narrow room with a door at the end.");
  add_room("East", "You are in a large, open room with a door in each wall.");
  add_room("West", "You are in a small, dark room with a door in the wall.");
  add_room("South", "You are in a large, open room with a door in each wall.");

  add_item("Sword", "A sharp, double-edged sword.");
  add_item("Shield", "A large, wooden shield.");
  add_item("Key", "A small, golden key.");

  add_exit(0, 1);
  add_exit(0, 2);
  add_exit(1, 2);
  add_exit(1, 3);
  add_exit(2, 3);
  add_exit(2, 4);
  add_exit(3, 4);

  add_item_to_room(0, 0);
  add_item_to_room(1, 1);
  add_item_to_room(2, 2);

  int room = 0;
  while (1) {
    print_room(room);
    char input[100];
    printf("> ");
    gets(input);
    if (strcmp(input, "n") == 0) {
      if (room == 1 || room == 3) {
        room = rooms[room].exits[0];
      } else {
        printf("You can't go that way.\n");
      }
    } else if (strcmp(input, "s") == 0) {
      if (room == 0 || room == 4) {
        room = rooms[room].exits[0];
      } else {
        printf("You can't go that way.\n");
      }
    } else if (strcmp(input, "e") == 0) {
      if (room == 0 || room == 3) {
        room = rooms[room].exits[1];
      } else {
        printf("You can't go that way.\n");
      }
    } else if (strcmp(input, "w") == 0) {
      if (room == 0 || room == 4) {
        room = rooms[room].exits[0];
      } else {
        printf("You can't go that way.\n");
      }
    } else if (strcmp(input, "look") == 0) {
      print_room(room);
    } else if (strcmp(input, "get") == 0) {
      char item_name[100];
      printf("What item do you want to get? ");
      gets(item_name);
      int item = -1;
      for (int i = 0; i < n_items; i++) {
        if (strcmp(items[i].name, item_name) == 0) {
          item = i;
          break;
        }
      }
      if (item != -1) {
        if (rooms[room].n_items > 0) {
          for (int i = 0; i < rooms[room].n_items; i++) {
            if (rooms[room].items[i] == item) {
              printf("You got the %s.\n", items[item].name);
              rooms[room].n_items--;
              for (int j = i; j < rooms[room].n_items; j++) {
                rooms[room].items[j] = rooms[room].items[j + 1];
              }
              break;
            }
          }
        } else {
          printf("There are no items in this room.\n");
        }
      } else {
        printf("There is no such item in this room.\n");
      }
    } else if (strcmp(input, "quit") == 0) {
      break;
    } else {
      printf("I don't understand that command.\n");
    }
  }

  return 0;
}