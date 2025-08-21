//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Define the maze
char maze[10][10] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// Define the player's position
int playerX = 1;
int playerY = 1;

// Define the exit position
int exitX = 8;
int exitY = 8;

// Function to print the maze
void printMaze() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to move the player
void movePlayer(char direction) {
    switch (direction) {
        case 'w':
            if (maze[playerX - 1][playerY] != '#') {
                playerX--;
            }
            break;
        case 'a':
            if (maze[playerX][playerY - 1] != '#') {
                playerY--;
            }
            break;
        case 's':
            if (maze[playerX + 1][playerY] != '#') {
                playerX++;
            }
            break;
        case 'd':
            if (maze[playerX][playerY + 1] != '#') {
                playerY++;
            }
            break;
    }
}

// Function to check if the player has reached the exit
int checkExit() {
    return playerX == exitX && playerY == exitY;
}

// Main function
int main() {
    // Print the welcome message
    printf("Welcome to the Medieval Maze!\n");
    printf("Your goal is to reach the exit without getting lost.\n");
    printf("Use the following commands to move:\n");
    printf("w: up\n");
    printf("a: left\n");
    printf("s: down\n");
    printf("d: right\n");

    // Print the maze
    printMaze();

    // Get the player's input
    char input;
    while ((input = getchar()) != 'q') {
        // Move the player
        movePlayer(input);

        // Print the maze
        printMaze();

        // Check if the player has reached the exit
        if (checkExit()) {
            printf("Congratulations! You have reached the exit.\n");
            break;
        }
    }

    return 0;
}