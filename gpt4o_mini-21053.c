//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    int x;
    int y;
} Position;

void display_position(Position pos) {
    printf("Car is currently at position (%d, %d)\n", pos.x, pos.y);
}

void move_forward(Position *pos) {
    pos->y += 1;
    printf("Car moved forward!\n");
}

void move_backward(Position *pos) {
    pos->y -= 1;
    printf("Car moved backward!\n");
}

void move_left(Position *pos) {
    pos->x -= 1;
    printf("Car moved left!\n");
}

void move_right(Position *pos) {
    pos->x += 1;
    printf("Car moved right!\n");
}

void display_menu() {
    printf("Commands:\n");
    printf("1. Move Forward\n");
    printf("2. Move Backward\n");
    printf("3. Move Left\n");
    printf("4. Move Right\n");
    printf("5. Show Position\n");
    printf("6. Exit\n");
    printf("Enter your command: ");
}

int main() {
    Position car_pos = {0, 0};
    char command[MAX_COMMAND_LENGTH];

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    while (1) {
        display_menu();
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        
        // Check last character and replace newline with null terminator
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "1") == 0) {
            move_forward(&car_pos);
        } else if (strcmp(command, "2") == 0) {
            move_backward(&car_pos);
        } else if (strcmp(command, "3") == 0) {
            move_left(&car_pos);
        } else if (strcmp(command, "4") == 0) {
            move_right(&car_pos);
        } else if (strcmp(command, "5") == 0) {
            display_position(car_pos);
        } else if (strcmp(command, "6") == 0) {
            printf("Exiting the simulation. Bye!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }

        // Small delay to make the UI feel more natural
        sleep(1);
        printf("\n");
    }

    return 0;
}