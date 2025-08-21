//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int playerX = 0, playerY = 0;
    int ghostX = 0, ghostY = 0;
    int house[10][10];
    int i, j;

    // Initialize the house with walls and doors
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (i == 0 || i == 9 || j == 0 || j == 9)
                house[i][j] = 1;
            else
                house[i][j] = 0;
        }
    }

    // Place the player and ghost in random locations
    playerX = rand() % 10;
    playerY = rand() % 10;
    while (house[playerX][playerY] == 1) {
        playerX = rand() % 10;
        playerY = rand() % 10;
    }
    ghostX = rand() % 10;
    ghostY = rand() % 10;
    while (house[ghostX][ghostY] == 1) {
        ghostX = rand() % 10;
        ghostY = rand() % 10;
    }

    // Print the initial state of the house
    printf("+---+---+---+---+---+---+---+---+---+---+\n");
    for (i = 0; i < 10; i++) {
        printf("|");
        for (j = 0; j < 10; j++) {
            if (house[i][j] == 1)
                printf(" ");
            else
                printf("X");
        }
        printf("|\n");
    }
    printf("+---+---+---+---+---+---+---+---+---+---+\n");

    // Main game loop
    while (1) {
        // Print the current state of the house
        printf("\n");
        for (i = 0; i < 10; i++) {
            printf("|");
            for (j = 0; j < 10; j++) {
                if (house[i][j] == 1)
                    printf(" ");
                else
                    printf("X");
            }
            printf("|\n");
        }
        printf("+---+---+---+---+---+---+---+---+---+---+\n");

        // Move the ghost towards the player
        if (ghostX < playerX)
            ghostX++;
        else if (ghostX > playerX)
            ghostX--;
        if (ghostY < playerY)
            ghostY++;
        else if (ghostY > playerY)
            ghostY--;

        // Check if the ghost has caught the player
        if (ghostX == playerX && ghostY == playerY) {
            printf("The ghost has caught you! Game over.\n");
            break;
        }

        // Move the player
        char move;
        printf("Enter your move (w/a/s/d): ");
        scanf("%c", &move);
        switch (move) {
            case 'w':
                if (playerY > 0 && house[playerX][playerY - 1] == 0)
                    playerY--;
                break;
            case 'a':
                if (playerX > 0 && house[playerX - 1][playerY] == 0)
                    playerX--;
                break;
            case's':
                if (playerY < 9 && house[playerX][playerY + 1] == 0)
                    playerY++;
                break;
            case 'd':
                if (playerX < 9 && house[playerX + 1][playerY] == 0)
                    playerX++;
                break;
            default:
                printf("Invalid move. Use w/a/s/d.\n");
        }

        // Check if the player has reached the exit
        if (playerX == 9 && playerY == 9) {
            printf("Congratulations! You have escaped the haunted house.\n");
            break;
        }
    }

    return 0;
}