//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to generate a random dungeon layout
void generateDungeonLayout(int width, int height) {
    int rooms[width][height];

    // Initialize all rooms as unoccupied
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            rooms[i][j] = 0;
        }
    }

    // Generate rooms
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            int roomSize = rand() % 5 + 1; // Room size between 1 and 5

            for (int k = 0; k < roomSize; k++) {
                int x = i + rand() % (width - roomSize + 1);
                int y = j + rand() % (height - roomSize + 1);

                while (x == i || y == j || x == i - roomSize || y == j - roomSize) {
                    x = i + rand() % (width - roomSize + 1);
                    y = j + rand() % (height - roomSize + 1);
                }

                rooms[x][y] = 1; // Mark room as occupied
            }
        }
    }

    // Print dungeon layout
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (rooms[i][j] == 1) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    int width = 20, height = 20;
    generateDungeonLayout(width, height);
    return 0;
}