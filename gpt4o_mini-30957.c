//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int ghostX, ghostY;
int score = 0;

void initializeGame() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Wall
            } else {
                grid[i][j] = '.'; // Pellet
            }
        }
    }
    pacmanX = HEIGHT / 2;
    pacmanY = WIDTH / 2;
    ghostX = 1;
    ghostY = 1;
}

void printGrid() {
    system("clear"); // Use 'clear' command for Linux
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacmanX && j == pacmanY) {
                printf("P ");
            } else if (i == ghostX && j == ghostY) {
                printf("G "); // Ghost
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void moveGhost() {
    if(pacmanX > ghostX) ghostX++;
    else if(pacmanX < ghostX) ghostX--;

    if(pacmanY > ghostY) ghostY++;
    else if(pacmanY < ghostY) ghostY--;
}

void updateGame(char input) {
    switch(input) {
        case 'w':
            if(pacmanX > 1) pacmanX--;
            break;
        case 's':
            if(pacmanX < HEIGHT - 2) pacmanX++;
            break;
        case 'a':
            if(pacmanY > 1) pacmanY--;
            break;
        case 'd':
            if(pacmanY < WIDTH - 2) pacmanY++;
            break;
    }
    
    if (grid[pacmanX][pacmanY] == '.') {
        score += 10;
        grid[pacmanX][pacmanY] = ' ';
    }
}

int main() {
    initializeGame();
    while (1) {
        printGrid();

        if (kbhit()) {
            char input = getchar();
            if (input == 'q') break; // Exit
            updateGame(input);
        }

        moveGhost();

        // Check for collision
        if (pacmanX == ghostX && pacmanY == ghostY) {
            printf("Game Over! Your score was: %d\n", score);
            break;
        }

        usleep(200000); // Sleep for 200ms
    }
    return 0;
}