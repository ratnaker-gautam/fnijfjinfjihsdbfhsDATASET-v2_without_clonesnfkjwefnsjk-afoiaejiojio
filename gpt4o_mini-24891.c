//GPT-4o-mini DATASET v1.0 Category: Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH + 1] = {
    "####################",
    "#         #        #",
    "# ##### ### ####### #",
    "# #   #       #    #",
    "# # ### ##### # ## #",
    "# #   #   # # #  # #",
    "# ##### # # # ## # #",
    "#       # #  #    #",
    "####################",
};

int playerX = 1;
int playerY = 1;

void printMaze() {
    system("clear;"); // Clear the console
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", maze[y]);
    }
}

void placePlayer() {
    maze[playerY][playerX] = 'P';
}

void removePlayer() {
    maze[playerY][playerX] = ' ';
}

int isValidMove(int newX, int newY) {
    if (newX < 0 || newX >= WIDTH ||
        newY < 0 || newY >= HEIGHT) {
        return 0;
    }
    if (maze[newY][newX] == '#') {
        return 0; // Wall
    }
    return 1;
}

void movePlayer(int newX, int newY) {
    if (isValidMove(newX, newY)) {
        removePlayer();
        playerX = newX;
        playerY = newY;
        placePlayer();
    }
}

void showInstructions() {
    printf("Instructions:\n");
    printf("Use 'W' to move Up\n");
    printf("Use 'S' to move Down\n");
    printf("Use 'A' to move Left\n");
    printf("Use 'D' to move Right\n");
    printf("Press 'Q' to quit\n");
}

int main() {
    char input;
    maze[playerY][playerX] = 'P'; // Place player in initial position

    showInstructions();

    while (1) {
        printMaze();
        printf("Your move: ");
        input = getchar();
        while (getchar() != '\n'); // Clear input buffer

        if (input == 'W' || input == 'w') {
            movePlayer(playerX, playerY - 1);
        } else if (input == 'S' || input == 's') {
            movePlayer(playerX, playerY + 1);
        } else if (input == 'A' || input == 'a') {
            movePlayer(playerX - 1, playerY);
        } else if (input == 'D' || input == 'd') {
            movePlayer(playerX + 1, playerY);
        } else if (input == 'Q' || input == 'q') {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Invalid input. Please try again.\n");
        }
        sleep(1);
    }

    return 0;
}