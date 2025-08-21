//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DRONES 10
#define MAX_CMD_LEN 100

// Drone structure
typedef struct {
  int id;
  char name[20];
  int x;
  int y;
  int z;
  char status[20];
} Drone;

// Command structure
typedef struct {
  char cmd[MAX_CMD_LEN];
  int drone_id;
} Command;

// Function to print the drone list
void print_drone_list(Drone *drones, int num_drones) {
  printf("Drone List:\n");
  for (int i = 0; i < num_drones; i++) {
    printf("  ID: %d, Name: %s, Position: (%d, %d, %d), Status: %s\n",
           drones[i].id, drones[i].name, drones[i].x, drones[i].y, drones[i].z, drones[i].status);
  }
}

// Function to get a random command
Command get_random_command(Drone *drones, int num_drones) {
  Command cmd;

  // Generate a random command
  srand(time(NULL));
  int cmd_type = rand() % 3;
  switch (cmd_type) {
  case 0:  // Move command
    snprintf(cmd.cmd, MAX_CMD_LEN, "move %d %d %d", rand() % 100, rand() % 100, rand() % 100);
    break;
  case 1:  // Rotate command
    snprintf(cmd.cmd, MAX_CMD_LEN, "rotate %d %d %d", rand() % 360, rand() % 360, rand() % 360);
    break;
  case 2:  // Takeoff/land command
    snprintf(cmd.cmd, MAX_CMD_LEN, "takeoff");
    break;
  }

  // Choose a random drone
  cmd.drone_id = rand() % num_drones;

  return cmd;
}

// Function to execute a command
void execute_command(Drone *drones, int num_drones, Command cmd) {
  // Get the drone
  Drone *drone = &drones[cmd.drone_id];

  // Parse the command
  char *tokens[3];
  char *token = strtok(cmd.cmd, " ");
  int i = 0;
  while (token != NULL) {
    tokens[i++] = token;
    token = strtok(NULL, " ");
  }

  // Execute the command
  if (strcmp(tokens[0], "move") == 0) {
    drone->x = atoi(tokens[1]);
    drone->y = atoi(tokens[2]);
    drone->z = atoi(tokens[3]);
    strcpy(drone->status, "Moving");
  } else if (strcmp(tokens[0], "rotate") == 0) {
    drone->x = atoi(tokens[1]);
    drone->y = atoi(tokens[2]);
    drone->z = atoi(tokens[3]);
    strcpy(drone->status, "Rotating");
  } else if (strcmp(tokens[0], "takeoff") == 0) {
    drone->z = 100;
    strcpy(drone->status, "Flying");
  } else if (strcmp(tokens[0], "land") == 0) {
    drone->z = 0;
    strcpy(drone->status, "Landed");
  }
}

// Main function
int main() {
  // Create a list of drones
  Drone drones[MAX_DRONES];
  for (int i = 0; i < MAX_DRONES; i++) {
    drones[i].id = i;
    sprintf(drones[i].name, "Drone %d", i);
    drones[i].x = 0;
    drones[i].y = 0;
    drones[i].z = 0;
    strcpy(drones[i].status, "Landed");
  }

  // Print the drone list
  print_drone_list(drones, MAX_DRONES);

  // Generate a random command
  Command cmd = get_random_command(drones, MAX_DRONES);

  // Execute the command
  execute_command(drones, MAX_DRONES, cmd);

  // Print the drone list again
  print_drone_list(drones, MAX_DRONES);

  return 0;
}