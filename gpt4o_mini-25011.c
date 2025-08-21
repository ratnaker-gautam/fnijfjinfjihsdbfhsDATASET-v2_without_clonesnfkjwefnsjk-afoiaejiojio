//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

/* Define the grid size */
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

/* Robot Structure */
typedef struct {
    int x, y;
} Robot;

/* Function to initialize the robot's starting position */
void initialize_robot(Robot *robot) {
    robot->x = 0; // Start at the top-left corner
    robot->y = 0;
    printf("🤖 Robot is initialized at position (%d, %d).\n", robot->x, robot->y);
}

/* Function to print the grid */
void print_grid(Robot *robot) {
    printf("\nCurrent grid:\n");
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            if (i == robot->y && j == robot->x) {
                printf("🤖 "); // Robot's position
            } else {
                printf("⬜ "); // Empty space
            }
        }
        printf("\n");
    }
    printf("\n");
}

/* Move the robot based on user input */
void move_robot(Robot *robot, char direction) {
    switch (direction) {
        case 'w': // Up
            if (robot->y > 0) {
                robot->y--;
                printf("✨ Moving up! 🚀\n");
            } else {
                printf("🚫 Can't move up, I'm at the edge!\n");
            }
            break;
        case 's': // Down
            if (robot->y < GRID_HEIGHT - 1) {
                robot->y++;
                printf("✨ Moving down! 🚀\n");
            } else {
                printf("🚫 Can't move down, I'm at the edge!\n");
            }
            break;
        case 'a': // Left
            if (robot->x > 0) {
                robot->x--;
                printf("✨ Moving left! 🚀\n");
            } else {
                printf("🚫 Can't move left, I'm at the edge!\n");
            }
            break;
        case 'd': // Right
            if (robot->x < GRID_WIDTH - 1) {
                robot->x++;
                printf("✨ Moving right! 🚀\n");
            } else {
                printf("🚫 Can't move right, I'm at the edge!\n");
            }
            break;
        default:
            printf("❓ Unknown command! Use 'w', 'a', 's', or 'd'.\n");
            break;
    }
}

/* Main function to control the robot */
int main() {
    char command;
    Robot my_robot;

    initialize_robot(&my_robot);
    
    while (true) {
        print_grid(&my_robot);
        printf("🕹️ Type 'w' to move up, 's' to move down, 'a' to move left, 'd' to move right, or 'q' to quit: ");
        
        command = getchar();
        while (getchar() != '\n'); // Clear the input buffer
        
        if (command == 'q') {
            printf("👋 Goodbye! The robot's journey ends here.\n");
            break;
        }
        
        move_robot(&my_robot, command);
        
        // A little delay to make it fun
        usleep(500000); // Sleep for half a second
    }

    return 0;
}