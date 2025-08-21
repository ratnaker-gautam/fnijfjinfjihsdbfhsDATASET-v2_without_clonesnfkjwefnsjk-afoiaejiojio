//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
    char direction;
} Vehicle;

void init_vehicle(Vehicle *v) {
    v->x = GRID_SIZE / 2;
    v->y = GRID_SIZE / 2;
    v->direction = 'N'; // default direction North
}

void display_grid(Vehicle *v) {
    system("clear");
    for(int i = 0; i < GRID_SIZE; i++) {
        for(int j = 0; j < GRID_SIZE; j++) {
            if(i == v->y && j == v->x) {
                printf("V "); // Vehicle representation
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("Vehicle is facing %c\n", v->direction);
}

void move_vehicle(Vehicle *v, char command) {
    switch (command) {
        case 'w': // Forward
            if(v->direction == 'N' && v->y > 0) v->y--;
            if(v->direction == 'E' && v->x < GRID_SIZE - 1) v->x++;
            if(v->direction == 'S' && v->y < GRID_SIZE - 1) v->y++;
            if(v->direction == 'W' && v->x > 0) v->x--;
            break;
        case 's': // Backward
            if(v->direction == 'N' && v->y < GRID_SIZE - 1) v->y++;
            if(v->direction == 'E' && v->x > 0) v->x--;
            if(v->direction == 'S' && v->y > 0) v->y--;
            if(v->direction == 'W' && v->x < GRID_SIZE - 1) v->x++;
            break;
        case 'a': // Left
            switch (v->direction) {
                case 'N': v->direction = 'W'; break;
                case 'W': v->direction = 'S'; break;
                case 'S': v->direction = 'E'; break;
                case 'E': v->direction = 'N'; break;
            }
            break;
        case 'd': // Right
            switch (v->direction) {
                case 'N': v->direction = 'E'; break;
                case 'E': v->direction = 'S'; break;
                case 'S': v->direction = 'W'; break;
                case 'W': v->direction = 'N'; break;
            }
            break;
        default:
            break;
    }
}

int main() {
    Vehicle v;
    init_vehicle(&v);
  
    char command;

    printf("Control the vehicle with 'w' (forward), 's' (backward), 'a' (left), 'd' (right), 'q' to quit.\n");

    while (1) {
        display_grid(&v);
        command = getchar();
        if (command == 'q') {
            break;
        }
        move_vehicle(&v, command);
        while(getchar() != '\n'); // Clear input buffer
        usleep(200000); // Sleep for 200 milliseconds
    }
  
    return 0;
}