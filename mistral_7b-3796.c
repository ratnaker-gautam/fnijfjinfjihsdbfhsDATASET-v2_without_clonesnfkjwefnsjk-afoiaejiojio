//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VEHICLES 10
#define MAX_COMMANDS 5

typedef struct {
    char name[20];
    int x, y;
    bool is_on;
} Vehicle;

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    POWER
} Command;

typedef struct {
    Command cmd;
    int power_level;
} RemoteCommand;

void initialize_vehicles(Vehicle *vehicles) {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        strcpy(vehicles[i].name, "Vehicle_");
        vehicles[i].x = 0;
        vehicles[i].y = 0;
        vehicles[i].is_on = false;
    }
}

void process_command(Vehicle *vehicles, RemoteCommand cmd) {
    int index = cmd.cmd - 'A';
    if (index >= 0 && index < MAX_VEHICLES) {
        switch (cmd.cmd) {
            case FORWARD:
                vehicles[index].x++;
                break;
            case BACKWARD:
                vehicles[index].x--;
                break;
            case LEFT:
                vehicles[index].y--;
                break;
            case RIGHT:
                vehicles[index].y++;
                break;
            case POWER:
                vehicles[index].is_on = cmd.power_level > 50;
                break;
        }
    }
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    initialize_vehicles(vehicles);

    RemoteCommand commands[MAX_COMMANDS];

    for (int i = 0; i < MAX_COMMANDS; i++) {
        commands[i].cmd = i + 'A';
        commands[i].power_level = rand() % 101;
        process_command(vehicles, commands[i]);
    }

    for (int i = 0; i < MAX_VEHICLES; i++) {
        printf("Vehicle %s is at (%d, %d) and is %s.\n", vehicles[i].name, vehicles[i].x, vehicles[i].y, vehicles[i].is_on ? "on" : "off");
    }

    return 0;
}