//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100

void takeoff() {
    printf("Drone taking off...\n");
    // Simulation of the takeoff sequence
    sleep(2);
    printf("Drone is now airborne.\n");
}

void land() {
    printf("Drone landing...\n");
    // Simulation of the landing sequence
    sleep(2);
    printf("Drone has landed safely.\n");
}

void move_forward(int distance) {
    printf("Drone moving forward %d meters...\n", distance);
    // Simulation of moving forward
    sleep(2);
    printf("Drone has moved forward %d meters.\n", distance);
}

void move_backward(int distance) {
    printf("Drone moving backward %d meters...\n", distance);
    // Simulation of moving backward
    sleep(2);
    printf("Drone has moved backward %d meters.\n", distance);
}

void turn_left(int degrees) {
    printf("Drone turning left %d degrees...\n", degrees);
    // Simulation of turning left
    sleep(2);
    printf("Drone has turned left %d degrees.\n", degrees);
}

void turn_right(int degrees) {
    printf("Drone turning right %d degrees...\n", degrees);
    // Simulation of turning right
    sleep(2);
    printf("Drone has turned right %d degrees.\n", degrees);
}

void display_menu() {
    printf("\nDrone Remote Control Menu:\n");
    printf("1. Take Off\n");
    printf("2. Land\n");
    printf("3. Move Forward\n");
    printf("4. Move Backward\n");
    printf("5. Turn Left\n");
    printf("6. Turn Right\n");
    printf("0. Exit\n");
    printf("Please enter your command: ");
}

int main() {
    int command = -1;

    while (command != 0) {
        display_menu();
        char input[MAX_COMMAND_LENGTH];
        
        // Read command from standard input
        fgets(input, sizeof(input), stdin);
        command = atoi(input);

        switch (command) {
            case 1:
                takeoff();
                break;
            case 2:
                land();
                break;
            case 3: {
                int distance;
                printf("Enter distance to move forward (in meters): ");
                fgets(input, sizeof(input), stdin);
                distance = atoi(input);
                move_forward(distance);
                break;
            }
            case 4: {
                int distance;
                printf("Enter distance to move backward (in meters): ");
                fgets(input, sizeof(input), stdin);
                distance = atoi(input);
                move_backward(distance);
                break;
            }
            case 5: {
                int degrees;
                printf("Enter degrees to turn left: ");
                fgets(input, sizeof(input), stdin);
                degrees = atoi(input);
                turn_left(degrees);
                break;
            }
            case 6: {
                int degrees;
                printf("Enter degrees to turn right: ");
                fgets(input, sizeof(input), stdin);
                degrees = atoi(input);
                turn_right(degrees);
                break;
            }
            case 0:
                printf("Exiting the drone remote control program...\n");
                break;
            default:
                printf("Invalid command, please try again.\n");
                break;
        }
    }

    return 0;
}