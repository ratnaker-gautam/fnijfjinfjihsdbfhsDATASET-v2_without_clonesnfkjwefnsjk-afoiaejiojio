//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: artistic
// Elevator Simulation in C
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

// Elevator Structure
typedef struct {
    int floor;
    int direction;
    bool is_moving;
} elevator_t;

// User Structure
typedef struct {
    int floor;
    bool is_inside;
} user_t;

// Elevator Array
elevator_t elevators[10];

// User Array
user_t users[10];

// Floor Count
int floor_count = 10;

// Elevator Movement
void move_elevator(int floor, int direction) {
    for (int i = 0; i < floor_count; i++) {
        if (elevators[i].floor == floor && elevators[i].direction == direction) {
            elevators[i].is_moving = true;
        }
    }
}

// User Movement
void move_user(int floor, bool is_inside) {
    for (int i = 0; i < floor_count; i++) {
        if (users[i].floor == floor && users[i].is_inside == is_inside) {
            users[i].is_inside = !is_inside;
        }
    }
}

// Main Function
int main() {
    // Initialize Elevators and Users
    for (int i = 0; i < floor_count; i++) {
        elevators[i].floor = i;
        elevators[i].direction = 0;
        elevators[i].is_moving = false;

        users[i].floor = i;
        users[i].is_inside = false;
    }

    // Loop until user input
    while (true) {
        // Get User Input
        char input[10];
        printf("Enter a command: ");
        scanf("%s", input);

        // Process User Input
        if (strcmp(input, "up") == 0) {
            move_elevator(floor_count - 1, 1);
        } else if (strcmp(input, "down") == 0) {
            move_elevator(0, -1);
        } else if (strcmp(input, "enter") == 0) {
            move_user(floor_count - 1, true);
        } else if (strcmp(input, "exit") == 0) {
            move_user(0, false);
        } else if (strcmp(input, "move") == 0) {
            for (int i = 0; i < floor_count; i++) {
                if (elevators[i].is_moving) {
                    elevators[i].floor += elevators[i].direction;
                    elevators[i].is_moving = false;
                }
            }
        } else {
            printf("Invalid command\n");
        }

        // Print Elevator and User Information
        printf("Elevators: \n");
        for (int i = 0; i < floor_count; i++) {
            printf("Floor %d: %s\n", elevators[i].floor, elevators[i].is_moving ? "Moving" : "Not Moving");
        }
        printf("Users: \n");
        for (int i = 0; i < floor_count; i++) {
            printf("Floor %d: %s\n", users[i].floor, users[i].is_inside ? "Inside" : "Outside");
        }
    }
    return 0;
}