//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 100

void takeoff() {
    printf("Drone is taking off...\n");
}

void land() {
    printf("Drone is landing...\n");
}

void move_forward() {
    printf("Drone is moving forward...\n");
}

void move_backward() {
    printf("Drone is moving backward...\n");
}

void move_left() {
    printf("Drone is moving left...\n");
}

void move_right() {
    printf("Drone is moving right...\n");
}

void display_menu() {
    printf("\n=== Drone Remote Control ===\n");
    printf("1. Take Off\n");
    printf("2. Land\n");
    printf("3. Move Forward\n");
    printf("4. Move Backward\n");
    printf("5. Move Left\n");
    printf("6. Move Right\n");
    printf("7. Exit\n");
    printf("============================\n");
}

int main() {
    char choice[BUFFER_SIZE];

    while (1) {
        display_menu();
        printf("Choose an option (1-7): ");
        fgets(choice, BUFFER_SIZE, stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove newline character

        // Execute chosen command
        if (strcmp(choice, "1") == 0) {
            takeoff();
        } else if (strcmp(choice, "2") == 0) {
            land();
        } else if (strcmp(choice, "3") == 0) {
            move_forward();
        } else if (strcmp(choice, "4") == 0) {
            move_backward();
        } else if (strcmp(choice, "5") == 0) {
            move_left();
        } else if (strcmp(choice, "6") == 0) {
            move_right();
        } else if (strcmp(choice, "7") == 0) {
            printf("Exiting the program. Safe flying!\n");
            break;  // Exit the loop and end the program
        } else {
            printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}