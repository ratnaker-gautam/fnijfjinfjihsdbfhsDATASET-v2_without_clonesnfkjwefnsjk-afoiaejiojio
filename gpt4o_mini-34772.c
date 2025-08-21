//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PATH ' '
#define WALL '#'
#define PLAYER 'P'
#define GHOST 'G'
#define COIN 'O'

char maze[HEIGHT][WIDTH] = {
    "###################",
    "# O   #     O   #",
    "#   # ####### # #",
    "#O  #       # # #",
    "###### # # # # # #",
    "#   O    # G # O #",
    "#G###### # # #####",
    "#   O     #   O  #",
    "# ###############",
    "###################"
};

int playerX, playerY;
int ghostX = 1, ghostY = 5;
int coinsCollected = 0;

void setup() {
    playerX = 1;
    playerY = 1;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == playerY && j == playerX)
                printf("%c", PLAYER);
            else if (i == ghostY && j == ghostX)
                printf("%c", GHOST);
            else
                printf("%c", maze[i][j]);
        }
        printf("\n");
    }
    printf("Coins Collected: %d\n", coinsCollected);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int r;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    r = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
  
    if(r == 1) {
        return ch; // Return the character read
    }
    return 0; // Return 0 if no keyboard hit
}

void moveGhost() {
    if (playerX > ghostX) ghostX++; // Move ghost towards player
    else if (playerX < ghostX) ghostX--;
    if (playerY > ghostY) ghostY++; // Move ghost towards player
    else if (playerY < ghostY) ghostY--;
}

void collectCoin() {
    if (maze[playerY][playerX] == COIN) {
        coinsCollected++;
        maze[playerY][playerX] = PATH; // Clear coin from maze
    }
}

void movePlayer(char direction) {
    int newX = playerX;
    int newY = playerY;

    if (direction == 'w') newY--;
    else if (direction == 's') newY++;
    else if (direction == 'a') newX--;
    else if (direction == 'd') newX++;

    if (maze[newY][newX] != WALL) {
        playerX = newX;
        playerY = newY;
        collectCoin();
    }
}

int main() {
    setup();
    char input;

    while (1) {
        draw();
        if (kbhit()) {
            input = kbhit();
            if (input == 'q') break; // Quit game
            movePlayer(input);
        }
        moveGhost();
        
        // Check for ghost collision
        if (playerX == ghostX && playerY == ghostY) {
            printf("You've been caught by the ghost! Game Over.\n");
            break;
        }
        usleep(100000); // Add delay for ghost movement
    }

    return 0;
}