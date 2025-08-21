//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define the drone structure
typedef struct {
    int altitude;    // Current altitude of the drone
    int x;           // Current x position
    int y;           // Current y position
} Drone;

// Function to take off the drone
void take_off(Drone* drone) {
    drone->altitude = 10; // Takeoff height
    printf("Drone taking off! Current altitude: %d meters\n", drone->altitude);
}

// Function to land the drone
void land(Drone* drone) {
    drone->altitude = 0; // Landing
    printf("Drone landing! Current altitude: %d meters\n", drone->altitude);
}

// Function to move the drone forward
void move_forward(Drone* drone) {
    drone->y += 1; // Move forward in y direction
    printf("Drone moving forward! Current position: (%d, %d)\n", drone->x, drone->y);
}

// Function to move the drone backward
void move_backward(Drone* drone) {
    drone->y -= 1; // Move backward in y direction
    printf("Drone moving backward! Current position: (%d, %d)\n", drone->x, drone->y);
}

// Function to move the drone left
void move_left(Drone* drone) {
    drone->x -= 1; // Move left in x direction
    printf("Drone moving left! Current position: (%d, %d)\n", drone->x, drone->y);
}

// Function to move the drone right
void move_right(Drone* drone) {
    drone->x += 1; // Move right in x direction
    printf("Drone moving right! Current position: (%d, %d)\n", drone->x, drone->y);
}

// Function to make the drone hover
void hover(Drone* drone) {
    printf("Drone hovering at altitude: %d meters, Current position: (%d, %d)\n", drone->altitude, drone->x, drone->y);
}

// Function to display available commands
void display_help() {
    printf("\nAvailable commands:\n");
    printf("takeoff   - To take off the drone\n");
    printf("land      - To land the drone\n");
    printf("forward   - Move forward\n");
    printf("backward  - Move backward\n");
    printf("left      - Move left\n");
    printf("right     - Move right\n");
    printf("hover     - Make the drone hover\n");
    printf("help      - Display this help message\n");
    printf("exit      - Exit the program\n");
}

int main() {
    Drone drone = {0, 0, 0}; // Initialize the drone
    char command[20];

    printf("Welcome to the Drone Remote Control System!\n");
    printf("Type 'help' to see the list of commands.\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character

        if (strcmp(command, "takeoff") == 0) {
            take_off(&drone);
        } else if (strcmp(command, "land") == 0) {
            land(&drone);
        } else if (strcmp(command, "forward") == 0) {
            move_forward(&drone);
        } else if (strcmp(command, "backward") == 0) {
            move_backward(&drone);
        } else if (strcmp(command, "left") == 0) {
            move_left(&drone);
        } else if (strcmp(command, "right") == 0) {
            move_right(&drone);
        } else if (strcmp(command, "hover") == 0) {
            hover(&drone);
        } else if (strcmp(command, "help") == 0) {
            display_help();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Drone Remote Control System...\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}