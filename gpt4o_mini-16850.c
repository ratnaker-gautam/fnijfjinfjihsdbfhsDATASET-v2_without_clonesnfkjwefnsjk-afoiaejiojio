//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

void display_grid(Position user, Position target) {
    printf("\nCurrent Position: (%d, %d)   Target: (%d, %d)\n", user.x, user.y, target.x, target.y);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == user.y && j == user.x) {
                printf("[U] ");  // User position
            } else if (i == target.y && j == target.x) {
                printf("[T] ");  // Target position
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

double calculate_distance(Position a, Position b) {
    return sqrt(pow((b.x - a.x), 2) + pow((b.y - a.y), 2));
}

void perform_navigation(Position *user, Position target) {
    char command[50];
    while (user->x != target.x || user->y != target.y) {
        display_grid(*user, target);
        printf("Enter command (north, south, east, west) or type 'quit' to exit: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strcmp(command, "quit") == 0) {
            printf("Exiting navigation.\n");
            return;
        } else if (strcmp(command, "north") == 0 && user->y > 0) {
            user->y--;
        } else if (strcmp(command, "south") == 0 && user->y < GRID_SIZE - 1) {
            user->y++;
        } else if (strcmp(command, "east") == 0 && user->x < GRID_SIZE - 1) {
            user->x++;
        } else if (strcmp(command, "west") == 0 && user->x > 0) {
            user->x--;
        } else {
            printf("Invalid command or out of bounds! Try again.\n");
        }
    }
    
    printf("Congratulations! You've reached the target at (%d, %d).\n", target.x, target.y);
}

int main() {
    Position user = {0, 0}; // Starting position
    Position target = {5, 5}; // Target position

    printf("Welcome to the GPS Navigation Simulation!\n");
    perform_navigation(&user, target);

    return 0;
}