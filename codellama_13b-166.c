//Code Llama-13B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_COMMANDS 100

struct vehicle {
    int id;
    int x_pos;
    int y_pos;
    int speed;
    char direction;
};

struct command {
    char command;
    int id;
    int value;
};

void move_vehicle(struct vehicle* vehicle, struct command* command) {
    switch (command->command) {
        case 'f':
            vehicle->x_pos += command->value;
            break;
        case 'b':
            vehicle->x_pos -= command->value;
            break;
        case 'l':
            vehicle->y_pos += command->value;
            break;
        case 'r':
            vehicle->y_pos -= command->value;
            break;
        default:
            break;
    }
}

int main() {
    struct vehicle vehicles[MAX_VEHICLES];
    struct command commands[MAX_COMMANDS];
    int num_vehicles = 0;
    int num_commands = 0;
    char command[100];

    // Initialize vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].x_pos = 0;
        vehicles[i].y_pos = 0;
        vehicles[i].speed = 0;
        vehicles[i].direction = 'n';
    }

    // Initialize commands
    for (int i = 0; i < MAX_COMMANDS; i++) {
        commands[i].command = 'f';
        commands[i].id = 0;
        commands[i].value = 0;
    }

    // Parse commands
    while (scanf("%s", command) != EOF) {
        char* token = strtok(command, " ");
        int id = atoi(token);
        token = strtok(NULL, " ");
        char command = token[0];
        token = strtok(NULL, " ");
        int value = atoi(token);

        // Check if vehicle exists
        if (id >= num_vehicles) {
            printf("Error: Vehicle %d does not exist\n", id);
            continue;
        }

        // Move vehicle
        move_vehicle(&vehicles[id], &commands[num_commands]);
        num_commands++;
    }

    // Print final positions
    for (int i = 0; i < num_vehicles; i++) {
        printf("Vehicle %d: %d,%d\n", vehicles[i].id, vehicles[i].x_pos, vehicles[i].y_pos);
    }

    return 0;
}