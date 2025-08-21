//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>

int main() {
    int width = 40;
    int height = 25;
    int rooms[width][height];

    // Initialize rooms
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            rooms[i][j] = 0;
        }
    }

    // Create a room
    srand(time(NULL));
    int x = rand() % width;
    int y = rand() % height;
    rooms[x][y] = 1;

    // Fill rooms
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (rooms[i][j] == 1) {
                for (int k = 0; k < 5; k++) {
                    srand(time(NULL));
                    int nx = rand() % width;
                    int ny = rand() % height;
                    if (rooms[nx][ny] == 0) {
                        rooms[nx][ny] = 1;
                    }
                }
            }
        }
    }

    // Print rooms
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            printf("%3d", rooms[i][j]);
        }
        printf("\n");
    }

    return 0;
}