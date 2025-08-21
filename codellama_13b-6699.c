//Code Llama-13B DATASET v1.0 Category: Smart home automation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define NUM_ROOMS 5
#define MAX_DEVICES_PER_ROOM 10

typedef struct {
  char name[20];
  int state;
} device_t;

typedef struct {
  char name[20];
  device_t devices[MAX_DEVICES_PER_ROOM];
} room_t;

typedef struct {
  room_t rooms[NUM_ROOMS];
  int num_rooms;
} home_t;

void init_home(home_t *home) {
  home->num_rooms = 0;
  for (int i = 0; i < NUM_ROOMS; i++) {
    strcpy(home->rooms[i].name, "");
    for (int j = 0; j < MAX_DEVICES_PER_ROOM; j++) {
      strcpy(home->rooms[i].devices[j].name, "");
      home->rooms[i].devices[j].state = 0;
    }
  }
}

void add_room(home_t *home, char *room_name) {
  home->num_rooms++;
  strcpy(home->rooms[home->num_rooms - 1].name, room_name);
  for (int i = 0; i < MAX_DEVICES_PER_ROOM; i++) {
    strcpy(home->rooms[home->num_rooms - 1].devices[i].name, "");
    home->rooms[home->num_rooms - 1].devices[i].state = 0;
  }
}

void add_device(home_t *home, char *room_name, char *device_name) {
  for (int i = 0; i < home->num_rooms; i++) {
    if (strcmp(home->rooms[i].name, room_name) == 0) {
      for (int j = 0; j < MAX_DEVICES_PER_ROOM; j++) {
        if (strcmp(home->rooms[i].devices[j].name, "") == 0) {
          strcpy(home->rooms[i].devices[j].name, device_name);
          home->rooms[i].devices[j].state = 0;
          return;
        }
      }
    }
  }
}

void turn_on_device(home_t *home, char *room_name, char *device_name) {
  for (int i = 0; i < home->num_rooms; i++) {
    if (strcmp(home->rooms[i].name, room_name) == 0) {
      for (int j = 0; j < MAX_DEVICES_PER_ROOM; j++) {
        if (strcmp(home->rooms[i].devices[j].name, device_name) == 0) {
          home->rooms[i].devices[j].state = 1;
          return;
        }
      }
    }
  }
}

void turn_off_device(home_t *home, char *room_name, char *device_name) {
  for (int i = 0; i < home->num_rooms; i++) {
    if (strcmp(home->rooms[i].name, room_name) == 0) {
      for (int j = 0; j < MAX_DEVICES_PER_ROOM; j++) {
        if (strcmp(home->rooms[i].devices[j].name, device_name) == 0) {
          home->rooms[i].devices[j].state = 0;
          return;
        }
      }
    }
  }
}

void print_home_status(home_t *home) {
  printf("Home Status:\n");
  for (int i = 0; i < home->num_rooms; i++) {
    printf("Room %d: %s\n", i + 1, home->rooms[i].name);
    for (int j = 0; j < MAX_DEVICES_PER_ROOM; j++) {
      if (strcmp(home->rooms[i].devices[j].name, "") != 0) {
        printf("  Device %d: %s (%s)\n", j + 1, home->rooms[i].devices[j].name,
               home->rooms[i].devices[j].state ? "on" : "off");
      }
    }
  }
}

int main() {
  home_t home;
  init_home(&home);

  add_room(&home, "Living Room");
  add_room(&home, "Kitchen");
  add_room(&home, "Bedroom");
  add_device(&home, "Living Room", "TV");
  add_device(&home, "Living Room", "Lights");
  add_device(&home, "Kitchen", "Refrigerator");
  add_device(&home, "Kitchen", "Oven");
  add_device(&home, "Bedroom", "Lamp");
  add_device(&home, "Bedroom", "Alarm");

  turn_on_device(&home, "Living Room", "Lights");
  turn_on_device(&home, "Kitchen", "Refrigerator");
  turn_off_device(&home, "Bedroom", "Alarm");

  print_home_status(&home);

  return 0;
}