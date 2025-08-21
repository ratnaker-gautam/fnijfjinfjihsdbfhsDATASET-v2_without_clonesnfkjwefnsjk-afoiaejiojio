//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_DOORS 4
#define MAX_MONSTERS 10
#define MAX_TREASURE 5

typedef struct {
  int room_id;
  int doors[MAX_DOORS];
  int monsters[MAX_MONSTERS];
  int treasure[MAX_TREASURE];
} Room;

Room rooms[MAX_ROOMS];

void init_rooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].room_id = i;
    for (int j = 0; j < MAX_DOORS; j++) {
      rooms[i].doors[j] = 0;
    }
    for (int j = 0; j < MAX_MONSTERS; j++) {
      rooms[i].monsters[j] = 0;
    }
    for (int j = 0; j < MAX_TREASURE; j++) {
      rooms[i].treasure[j] = 0;
    }
  }
}

void init_doors() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    for (int j = 0; j < MAX_DOORS; j++) {
      if (i == 0) {
        rooms[i].doors[j] = 1;
      } else if (i == MAX_ROOMS - 1) {
        rooms[i].doors[j] = 0;
      } else {
        rooms[i].doors[j] = rand() % 2;
      }
    }
  }
}

void init_monsters() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    for (int j = 0; j < MAX_MONSTERS; j++) {
      rooms[i].monsters[j] = rand() % 2;
    }
  }
}

void init_treasure() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    for (int j = 0; j < MAX_TREASURE; j++) {
      rooms[i].treasure[j] = rand() % 2;
    }
  }
}

void print_rooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("Room %d: ", i);
    for (int j = 0; j < MAX_DOORS; j++) {
      printf("%d ", rooms[i].doors[j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  init_rooms();
  init_doors();
  init_monsters();
  init_treasure();
  print_rooms();
  return 0;
}