//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DRONES 10
#define MAX_COMMANDS 5

typedef struct {
    int id;
    int x;
    int y;
    int z;
} Drone;

Drone drones[MAX_DRONES];
char commands[MAX_COMMANDS][50];
int num_drones = 0;
int num_commands = 0;

void init_drone(Drone *drone, int id) {
    drone->id = id;
    drone->x = rand() % 100;
    drone->y = rand() % 100;
    drone->z = rand() % 100;
}

void print_drones() {
    printf("Drones:\n");
    for (int i = 0; i < num_drones; i++) {
        printf("ID: %d, Position: (%d, %d, %d)\n", drones[i].id, drones[i].x, drones[i].y, drones[i].z);
    }
}

void add_command(char *cmd) {
    strncpy(commands[num_commands], cmd, 50);
    num_commands++;
}

void execute_commands() {
    for (int i = 0; i < num_commands; i++) {
        char *tokens[10];
        int num_tokens = 0;
        char *cmd = commands[i];
        char *token = strtok(cmd, " ");
        while (token!= NULL) {
            tokens[num_tokens++] = token;
            token = strtok(NULL, " ");
        }
        if (num_tokens == 4 && strcmp(tokens[0], "move") == 0) {
            int dx = atoi(tokens[1]);
            int dy = atoi(tokens[2]);
            int dz = atoi(tokens[3]);
            for (int j = 0; j < num_drones; j++) {
                if (drones[j].id == atoi(tokens[0])) {
                    drones[j].x += dx;
                    drones[j].y += dy;
                    drones[j].z += dz;
                }
            }
        } else if (num_tokens == 1 && strcmp(tokens[0], "status") == 0) {
            printf("Current drone status:\n");
            print_drones();
        } else {
            printf("Invalid command: %s\n", cmd);
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_DRONES; i++) {
        init_drone(&drones[i], i);
    }

    char input[100];
    while (1) {
        printf("Enter command: ");
        fgets(input, 100, stdin);
        add_command(input);

        if (strcmp(input, "exit") == 0) {
            break;
        }
    }

    execute_commands();

    return 0;
}