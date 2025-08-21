//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'C'
#define GHOST 'G'
#define DOT '.'
#define EMPTY ' '

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int ghostX, ghostY;
int score = 0;
int gameOver = 0;

void setupGrid() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
    // Initialize Pac-Man and Ghost positions
    pacmanX = 0; pacmanY = 0;    
    ghostX = WIDTH - 1; ghostY = HEIGHT - 1;
    grid[pacmanY][pacmanX] = PACMAN;
    grid[ghostY][ghostX] = GHOST;

    // Populate some dots
    for(int i = 1; i < WIDTH - 1; i++) {
        for(int j = 1; j < HEIGHT - 1; j++) {
            if (rand() % 4 == 0) // Randomly place dots
                grid[j][i] = DOT;
        }
    }
}

void display() {
    system("clear");
    printf("Score: %d\n", score);
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void moveGhost() {
    if (pacmanX < ghostX) ghostX--;
    else if(pacmanX > ghostX) ghostX++;
    if (pacmanY < ghostY) ghostY--;
    else if(pacmanY > ghostY) ghostY++;
    
    if (ghostX == pacmanX && ghostY == pacmanY) {
        gameOver = 1;
    }
}

void updatePacman(char input) {
    grid[pacmanY][pacmanX] = EMPTY; // Clear previous position
    if (input == 'w' && pacmanY > 0) pacmanY--; // Move Up
    else if (input == 's' && pacmanY < HEIGHT - 1) pacmanY++; // Move Down
    else if (input == 'a' && pacmanX > 0) pacmanX--; // Move Left
    else if (input == 'd' && pacmanX < WIDTH - 1) pacmanX++; // Move Right

    if (grid[pacmanY][pacmanX] == DOT) {
        score += 10; // Increase score when eating a dot
    }
    grid[pacmanY][pacmanX] = PACMAN; // Update position
}

int main() {
    srand(time(NULL));
    setupGrid();

    while(!gameOver) {
        display();
        if (kbhit()) {
            char input = getchar();
            updatePacman(input);
        }
        moveGhost();
        usleep(200000); // Sleep for 200 milliseconds
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}