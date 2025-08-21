//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMS 10
#define MAX_SCARES 5

typedef struct {
  int room_number;
  int scare_level;
  int visited;
} Room;

Room rooms[ROOMS];

void init_rooms() {
  for (int i = 0; i < ROOMS; i++) {
    rooms[i].room_number = i + 1;
    rooms[i].scare_level = rand() % MAX_SCARES + 1;
    rooms[i].visited = 0;
  }
}

void print_rooms() {
  printf("Rooms:\n");
  for (int i = 0; i < ROOMS; i++) {
    printf("  Room %d: Scare level %d, Visited: %d\n", rooms[i].room_number, rooms[i].scare_level, rooms[i].visited);
  }
}

int main() {
  srand(time(NULL));

  init_rooms();
  print_rooms();

  int current_room = 1;
  int total_scares = 0;

  while (current_room != ROOMS) {
    printf("\nYou are in room %d.\n", current_room);

    int next_room = rand() % ROOMS + 1;
    if (next_room == current_room) {
      printf("You stay in the same room.\n");
    } else {
      rooms[current_room - 1].visited++;
      current_room = next_room;
      printf("You move to room %d.\n", current_room);

      int scare_level = rooms[current_room - 1].scare_level;
      total_scares += scare_level;
      printf("You get scared level %d.\n", scare_level);
    }
  }

  printf("\nYou have visited all the rooms.\n");
  printf("Total scares: %d\n", total_scares);

  return 0;
}