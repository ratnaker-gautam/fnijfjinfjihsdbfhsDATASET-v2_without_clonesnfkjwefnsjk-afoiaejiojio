//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROOMS 10
#define MAX_LIGHTS 10

typedef struct {
  char name[32];
  bool on;
} Light;

typedef struct {
  char name[32];
  Light lights[MAX_LIGHTS];
  int num_lights;
} Room;

Room rooms[MAX_ROOMS];
int num_rooms;

void add_room(char *name) {
  if (num_rooms >= MAX_ROOMS) {
    printf("Error: Too many rooms.\n");
    return;
  }

  strcpy(rooms[num_rooms].name, name);
  rooms[num_rooms].num_lights = 0;
  num_rooms++;
}

void add_light(char *room_name, char *light_name) {
  int i;

  for (i = 0; i < num_rooms; i++) {
    if (strcmp(rooms[i].name, room_name) == 0) {
      if (rooms[i].num_lights >= MAX_LIGHTS) {
        printf("Error: Too many lights in room %s.\n", room_name);
        return;
      }

      strcpy(rooms[i].lights[rooms[i].num_lights].name, light_name);
      rooms[i].lights[rooms[i].num_lights].on = false;
      rooms[i].num_lights++;
      return;
    }
  }

  printf("Error: Room %s not found.\n", room_name);
}

void toggle_light(char *room_name, char *light_name) {
  int i, j;

  for (i = 0; i < num_rooms; i++) {
    if (strcmp(rooms[i].name, room_name) == 0) {
      for (j = 0; j < rooms[i].num_lights; j++) {
        if (strcmp(rooms[i].lights[j].name, light_name) == 0) {
          rooms[i].lights[j].on = !rooms[i].lights[j].on;
          return;
        }
      }

      printf("Error: Light %s not found in room %s.\n", light_name, room_name);
      return;
    }
  }

  printf("Error: Room %s not found.\n", room_name);
}

void print_status() {
  int i, j;

  for (i = 0; i < num_rooms; i++) {
    printf("Room %s:\n", rooms[i].name);
    for (j = 0; j < rooms[i].num_lights; j++) {
      printf("  %s: %s\n", rooms[i].lights[j].name, rooms[i].lights[j].on ? "On" : "Off");
    }
  }
}

int main() {
  char command[128];

  add_room("Kitchen");
  add_room("Living Room");
  add_room("Bedroom");

  add_light("Kitchen", "Ceiling Light");
  add_light("Kitchen", "Under Cabinet Light");
  add_light("Living Room", "Sofa Light");
  add_light("Living Room", "TV Light");
  add_light("Bedroom", "Bedside Lamp");
  add_light("Bedroom", "Ceiling Light");

  while (true) {
    printf("> ");
    fgets(command, sizeof(command), stdin);

    if (strcmp(command, "exit\n") == 0) {
      break;
    } else if (strncmp(command, "toggle ", 7) == 0) {
      char room_name[32];
      char light_name[32];

      sscanf(command, "toggle %s %s", room_name, light_name);
      toggle_light(room_name, light_name);
    } else if (strcmp(command, "status\n") == 0) {
      print_status();
    } else {
      printf("Error: Unknown command.\n");
    }
  }

  return 0;
}