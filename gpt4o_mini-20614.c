//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 100

typedef struct {
    int x;
    int y;
} Vehicle;

void initialize_vehicle(Vehicle *v) {
    v->x = 0;
    v->y = 0;
    printf("Vehicle initialized at position (%d, %d)\n", v->x, v->y);
}

void move_forward(Vehicle *v) {
    v->y += 1;
    printf("Vehicle moved forward to position (%d, %d)\n", v->x, v->y);
}

void move_backward(Vehicle *v) {
    v->y -= 1;
    printf("Vehicle moved backward to position (%d, %d)\n", v->x, v->y);
}

void move_left(Vehicle *v) {
    v->x -= 1;
    printf("Vehicle moved left to position (%d, %d)\n", v->x, v->y);
}

void move_right(Vehicle *v) {
    v->x += 1;
    printf("Vehicle moved right to position (%d, %d)\n", v->x, v->y);
}

void stop_vehicle() {
    printf("Vehicle stopped.\n");
}

void print_help() {
    printf("Commands:\n");
    printf("  w - Move forward\n");
    printf("  s - Move backward\n");
    printf("  a - Move left\n");
    printf("  d - Move right\n");
    printf("  q - Quit\n");
    printf("  h - Help\n");
}

int main() {
    Vehicle vehicle;
    char command[BUFFER_SIZE];

    initialize_vehicle(&vehicle);
    print_help();

    while (1) {
        printf("Enter command: ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "w") == 0) {
            move_forward(&vehicle);
        } else if (strcmp(command, "s") == 0) {
            move_backward(&vehicle);
        } else if (strcmp(command, "a") == 0) {
            move_left(&vehicle);
        } else if (strcmp(command, "d") == 0) {
            move_right(&vehicle);
        } else if (strcmp(command, "h") == 0) {
            print_help();
        } else if (strcmp(command, "q") == 0) {
            stop_vehicle();
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid command! Type 'h' for help.\n");
        }
    }

    return 0;
}