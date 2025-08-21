//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of lights and rooms
#define MAX_LIGHTS 16
#define MAX_ROOMS 8

// Define the structure of a light
typedef struct {
  bool on;
  char *name;
} light;

// Define the structure of a room
typedef struct {
  char *name;
  light lights[MAX_LIGHTS];
  int num_lights;
} room;

// Create an array of rooms
room rooms[MAX_ROOMS];

// Initialize the smart home
void init_smart_home() {
  // Create the rooms
  rooms[0].name = "Living Room";
  rooms[1].name = "Kitchen";
  rooms[2].name = "Bedroom";
  rooms[3].name = "Bathroom";

  // Create the lights
  rooms[0].lights[0].name = "Ceiling Light";
  rooms[0].lights[1].name = "Lamp";
  rooms[1].lights[0].name = "Ceiling Light";
  rooms[1].lights[1].name = "Under-cabinet Light";
  rooms[2].lights[0].name = "Ceiling Light";
  rooms[2].lights[1].name = "Bedside Lamp";
  rooms[3].lights[0].name = "Ceiling Light";
  rooms[3].lights[1].name = "Vanity Light";

  // Set the number of lights in each room
  rooms[0].num_lights = 2;
  rooms[1].num_lights = 2;
  rooms[2].num_lights = 2;
  rooms[3].num_lights = 2;
}

// Turn on a light
void turn_on_light(char *room_name, char *light_name) {
  // Find the room
  room *room = NULL;
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (strcmp(rooms[i].name, room_name) == 0) {
      room = &rooms[i];
      break;
    }
  }

  // Find the light
  light *light = NULL;
  for (int i = 0; i < room->num_lights; i++) {
    if (strcmp(room->lights[i].name, light_name) == 0) {
      light = &room->lights[i];
      break;
    }
  }

  // Turn on the light
  if (light != NULL) {
    light->on = true;
  }
}

// Turn off a light
void turn_off_light(char *room_name, char *light_name) {
  // Find the room
  room *room = NULL;
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (strcmp(rooms[i].name, room_name) == 0) {
      room = &rooms[i];
      break;
    }
  }

  // Find the light
  light *light = NULL;
  for (int i = 0; i < room->num_lights; i++) {
    if (strcmp(room->lights[i].name, light_name) == 0) {
      light = &room->lights[i];
      break;
    }
  }

  // Turn off the light
  if (light != NULL) {
    light->on = false;
  }
}

// Get the status of a light
bool get_light_status(char *room_name, char *light_name) {
  // Find the room
  room *room = NULL;
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (strcmp(rooms[i].name, room_name) == 0) {
      room = &rooms[i];
      break;
    }
  }

  // Find the light
  light *light = NULL;
  for (int i = 0; i < room->num_lights; i++) {
    if (strcmp(room->lights[i].name, light_name) == 0) {
      light = &room->lights[i];
      break;
    }
  }

  // Get the status of the light
  if (light != NULL) {
    return light->on;
  } else {
    return false;
  }
}

// Main function
int main() {
  // Initialize the smart home
  init_smart_home();

  // Turn on the living room ceiling light
  turn_on_light("Living Room", "Ceiling Light");

  // Turn off the kitchen under-cabinet light
  turn_off_light("Kitchen", "Under-cabinet Light");

  // Get the status of the bedroom bedside lamp
  bool bedside_lamp_on = get_light_status("Bedroom", "Bedside Lamp");

  // Print the status of the bedside lamp
  printf("The bedside lamp is %s\n", bedside_lamp_on ? "on" : "off");

  return 0;
}