//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 30

typedef struct {
  char name[MAX_NAME_LENGTH];
  int x;
  int y;
} Location;

typedef struct {
  Location locations[MAX_LOCATIONS];
  int num_locations;
} Map;

void init_map(Map *map) {
  map->num_locations = 0;
}

void add_location(Map *map, char *name, int x, int y) {
  if (map->num_locations >= MAX_LOCATIONS) {
    printf("Error: too many locations\n");
    return;
  }

  strcpy(map->locations[map->num_locations].name, name);
  map->locations[map->num_locations].x = x;
  map->locations[map->num_locations].y = y;
  map->num_locations++;
}

int get_location_index(Map *map, char *name) {
  for (int i = 0; i < map->num_locations; i++) {
    if (strcmp(map->locations[i].name, name) == 0) {
      return i;
    }
  }

  return -1;
}

void print_map(Map *map) {
  for (int i = 0; i < map->num_locations; i++) {
    printf("%s (%d, %d)\n", map->locations[i].name, map->locations[i].x, map->locations[i].y);
  }
}

int main() {
  Map map;
  init_map(&map);

  add_location(&map, "221B Baker Street", 0, 0);
  add_location(&map, "Buckingham Palace", 10, 10);
  add_location(&map, "Tower of London", 20, 20);
  add_location(&map, "Trafalgar Square", 30, 30);
  add_location(&map, "Hyde Park", 40, 40);
  add_location(&map, "Westminster Abbey", 50, 50);
  add_location(&map, "London Eye", 60, 60);
  add_location(&map, "Madame Tussauds", 70, 70);
  add_location(&map, "British Museum", 80, 80);
  add_location(&map, "Natural History Museum", 90, 90);

  srand(time(NULL));

  while (1) {
    int current_x = rand() % 100;
    int current_y = rand() % 100;

    printf("Current location: (%d, %d)\n", current_x, current_y);

    int min_distance = 10000;
    int closest_location_index = -1;

    for (int i = 0; i < map.num_locations; i++) {
      int distance = abs(map.locations[i].x - current_x) + abs(map.locations[i].y - current_y);
      if (distance < min_distance) {
        min_distance = distance;
        closest_location_index = i;
      }
    }

    printf("Closest location: %s (distance: %d)\n", map.locations[closest_location_index].name, min_distance);

    char command[100];
    printf("> ");
    scanf("%s", command);

    if (strcmp(command, "quit") == 0) {
      break;
    } else if (strcmp(command, "goto") == 0) {
      char destination[100];
      scanf("%s", destination);

      int destination_index = get_location_index(&map, destination);
      if (destination_index == -1) {
        printf("Error: invalid destination\n");
      } else {
        current_x = map.locations[destination_index].x;
        current_y = map.locations[destination_index].y;
      }
    } else {
      printf("Error: invalid command\n");
    }
  }

  return 0;
}