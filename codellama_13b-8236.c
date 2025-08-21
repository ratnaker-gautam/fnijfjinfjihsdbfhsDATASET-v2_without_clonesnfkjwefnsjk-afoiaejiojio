//Code Llama-13B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VEHICLES 10
#define MAX_CMD_LEN 20

typedef struct {
  char name[20];
  int speed;
  int direction;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];

void init_vehicles() {
  for (int i = 0; i < MAX_VEHICLES; i++) {
    vehicles[i].name[0] = '\0';
    vehicles[i].speed = 0;
    vehicles[i].direction = 0;
  }
}

void update_vehicles(char *cmd) {
  char *cmd_type = strtok(cmd, " ");
  char *vehicle_name = strtok(NULL, " ");
  char *speed_str = strtok(NULL, " ");
  char *direction_str = strtok(NULL, " ");

  int speed = atoi(speed_str);
  int direction = atoi(direction_str);

  for (int i = 0; i < MAX_VEHICLES; i++) {
    if (strcmp(vehicles[i].name, vehicle_name) == 0) {
      vehicles[i].speed = speed;
      vehicles[i].direction = direction;
    }
  }
}

void print_vehicles() {
  for (int i = 0; i < MAX_VEHICLES; i++) {
    printf("Vehicle %s: speed %d, direction %d\n", vehicles[i].name, vehicles[i].speed, vehicles[i].direction);
  }
}

int main() {
  init_vehicles();

  char cmd[MAX_CMD_LEN];
  while (1) {
    printf("Enter command: ");
    fgets(cmd, MAX_CMD_LEN, stdin);
    cmd[strcspn(cmd, "\n")] = 0;
    update_vehicles(cmd);
    print_vehicles();
  }

  return 0;
}