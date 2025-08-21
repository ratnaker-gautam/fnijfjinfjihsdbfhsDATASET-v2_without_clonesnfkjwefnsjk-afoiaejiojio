//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // Initialize random number generator

    // Create a 10x10 array of rooms
    int rooms[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            rooms[i][j] = rand() % 3 + 1; // Randomly assign a number between 1 and 3 to each room
        }
    }

    // Print the haunted house layout
    printf("      ABCDEFGHIJ\n");
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", rooms[i][j]);
            if (j == 3 || j == 6) { // Center column
                printf(" |");
            } else {
                printf("   ");
            }
        }
        printf("\n");
        if (i == 3 || i == 6) { // Center row
            printf("---+---+---+\n");
        } else {
            printf("----+----+----+\n");
        }
    }
    printf("    1234567890\n");

    // Print the door locations
    for (int i = 0; i < 10; i++) {
        if (rooms[i][0] == 1) {
            printf("  1: ");
            for (int j = 0; j < 10; j++) {
                printf("%d", rooms[i][j]);
                if (j == 3 || j == 6) {
                    printf(" |");
                } else {
                    printf("   ");
                }
            }
            printf("\n");
        }
    }

    // Print the start and end locations
    printf("Start: ");
    for (int i = 0; i < 10; i++) {
        if (rooms[0][i] == 2) {
            printf("%d", i);
            if (i == 3 || i == 6) {
                printf(" |");
            } else {
                printf("   ");
            }
        }
    }
    printf("\nEnd: ");
    for (int i = 0; i < 10; i++) {
        if (rooms[9][i] == 2) {
            printf("%d", i);
            if (i == 3 || i == 6) {
                printf(" |");
            } else {
                printf("   ");
            }
        }
    }
    printf("\n");

    // Print the path
    int x = 0;
    int y = 0;
    while (x!= 9 || y!= 9) {
        if (rooms[x][y] == 2) {
            printf("%d ", x);
            if (y == 3 || y == 6) {
                printf(" |");
            } else {
                printf("   ");
            }
        } else {
            printf("   ");
            if (y == 3 || y == 6) {
                printf(" |");
            } else {
                printf("   ");
            }
        }
        if (x < 9) {
            x++;
        } else if (y < 9) {
            y++;
        } else {
            x = 0;
            y++;
        }
    }
    printf("\n");

    // Print the final message
    printf("Congratulations! You made it out alive!\n");

    return 0;
}