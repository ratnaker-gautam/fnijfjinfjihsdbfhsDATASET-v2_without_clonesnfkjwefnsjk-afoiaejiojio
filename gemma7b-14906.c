//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

void explore_space(int x, int y) {
    // Randomly generate a destination
    int dest_x = rand() % 10 + x;
    int dest_y = rand() % 10 + y;

    // Travel to the destination
    for (int i = 0; i < 10; i++) {
        // Print the current position
        printf("x: %d, y: %d\n", x, y);

        // Move in a random direction
        int direction = rand() % 4;
        switch (direction) {
            case 0:
                x++;
                break;
            case 1:
                x--;
                break;
            case 2:
                y++;
                break;
            case 3:
                y--;
                break;
        }

        // Check if the destination has been reached
        if (x == dest_x && y == dest_y) {
            printf("Congratulations! You have reached the destination!\n");
            break;
        }
    }

    // Print the final position
    printf("x: %d, y: %d\n", x, y);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Explore space
    explore_space(0, 0);

    return 0;
}