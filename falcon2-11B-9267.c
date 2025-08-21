//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 25

// Global variables
int playerX, playerY;
char map[HEIGHT][WIDTH];

int main() {
    // Initialize the map
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            map[i][j] = '.';
        }
    }

    // Display the map
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    int playerX = WIDTH / 2;
    int playerY = HEIGHT - 1;

    // Player movement
    while(1) {
        printf("\n");
        for(int i = 0; i < HEIGHT; i++) {
            for(int j = 0; j < WIDTH; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }

        // Handle input
        char input[2];
        printf("> ");
        fgets(input, 2, stdin);

        // Move player based on input
        if(strcmp(input, "w") == 0) {
            if(playerY > 0) {
                playerY--;
            }
        } else if(strcmp(input, "s") == 0) {
            if(playerY < HEIGHT - 1) {
                playerY++;
            }
        } else if(strcmp(input, "a") == 0) {
            if(playerX > 0) {
                playerX--;
            }
        } else if(strcmp(input, "d") == 0) {
            if(playerX < WIDTH - 1) {
                playerX++;
            }
        }

        // Update map based on player movement
        map[playerY][playerX] = 'P';

        // Check for win condition
        if(playerY == 0 && playerX == 0) {
            printf("You win!\n");
            break;
        }

        // Check for game over condition
        if(map[playerY][playerX] == '#') {
            printf("Game over!\n");
            break;
        }

        // Display map after player movement
        for(int i = 0; i < HEIGHT; i++) {
            for(int j = 0; j < WIDTH; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}