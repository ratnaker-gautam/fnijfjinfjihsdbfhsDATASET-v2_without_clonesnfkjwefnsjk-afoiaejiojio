//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_DRONES 100
#define MAX_COMMANDS 1000

typedef struct {
  int id;
  char *name;
  double x;
  double y;
  double z;
  double yaw;
  double pitch;
  double roll;
  int armed;
} drone_t;

typedef struct {
  int id;
  char *command;
  double value;
} command_t;

int main() {
  drone_t drones[MAX_DRONES];
  command_t commands[MAX_COMMANDS];

  // Initialize drones
  for (int i = 0; i < MAX_DRONES; i++) {
    drones[i].id = i;
    drones[i].name = NULL;
    drones[i].x = 0.0;
    drones[i].y = 0.0;
    drones[i].z = 0.0;
    drones[i].yaw = 0.0;
    drones[i].pitch = 0.0;
    drones[i].roll = 0.0;
    drones[i].armed = 0;
  }

  // Initialize commands
  for (int i = 0; i < MAX_COMMANDS; i++) {
    commands[i].id = i;
    commands[i].command = NULL;
    commands[i].value = 0.0;
  }

  // Read commands from file
  FILE *fp = fopen("commands.txt", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  char line[1024];
  int line_number = 0;
  while (fgets(line, sizeof(line), fp)) {
    line_number++;

    // Parse command
    char *command = strtok(line, " ");
    if (command == NULL) {
      fprintf(stderr, "Error parsing command on line %d\n", line_number);
      continue;
    }

    char *value = strtok(NULL, " ");
    if (value == NULL) {
      fprintf(stderr, "Error parsing value on line %d\n", line_number);
      continue;
    }

    // Store command
    commands[line_number].command = strdup(command);
    commands[line_number].value = atof(value);
  }

  fclose(fp);

  // Execute commands
  for (int i = 0; i < MAX_COMMANDS; i++) {
    command_t command = commands[i];

    if (strcmp(command.command, "arm") == 0) {
      // Arm drone
      drones[command.id].armed = 1;
    } else if (strcmp(command.command, "disarm") == 0) {
      // Disarm drone
      drones[command.id].armed = 0;
    } else if (strcmp(command.command, "takeoff") == 0) {
      // Take off drone
      drones[command.id].z = command.value;
    } else if (strcmp(command.command, "land") == 0) {
      // Land drone
      drones[command.id].z = 0.0;
    } else if (strcmp(command.command, "move_x") == 0) {
      // Move drone in x direction
      drones[command.id].x += command.value;
    } else if (strcmp(command.command, "move_y") == 0) {
      // Move drone in y direction
      drones[command.id].y += command.value;
    } else if (strcmp(command.command, "move_z") == 0) {
      // Move drone in z direction
      drones[command.id].z += command.value;
    } else if (strcmp(command.command, "rotate_yaw") == 0) {
      // Rotate drone around yaw axis
      drones[command.id].yaw += command.value;
    } else if (strcmp(command.command, "rotate_pitch") == 0) {
      // Rotate drone around pitch axis
      drones[command.id].pitch += command.value;
    } else if (strcmp(command.command, "rotate_roll") == 0) {
      // Rotate drone around roll axis
      drones[command.id].roll += command.value;
    } else {
      // Invalid command
      fprintf(stderr, "Error: invalid command '%s' on line %d\n", command.command, line_number);
    }
  }

  // Print drone states
  for (int i = 0; i < MAX_DRONES; i++) {
    drone_t drone = drones[i];

    printf("Drone %d:\n", drone.id);
    printf("  Name: %s\n", drone.name);
    printf("  Position: (%f, %f, %f)\n", drone.x, drone.y, drone.z);
    printf("  Orientation: (%f, %f, %f)\n", drone.yaw, drone.pitch, drone.roll);
    printf("  Armed: %d\n", drone.armed);
  }

  return 0;
}