//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define DOT '.'
#define GHOST 'G'
#define WALL '#'
#define EMPTY ' '

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int ghostX, ghostY;
int score = 0;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL;
            } else {
                grid[i][j] = DOT; // Place dots
            }
        }
    }
    pacmanX = HEIGHT / 2;
    pacmanY = WIDTH / 2;
    grid[pacmanX][pacmanY] = PACMAN;
    ghostX = 1;
    ghostY = 1;
    grid[ghostX][ghostY] = GHOST;
}

void draw_grid() {
    system("clear"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_pacman(int dx, int dy) {
    int newX = pacmanX + dx;
    int newY = pacmanY + dy;
    if (grid[newX][newY] != WALL) {
        grid[pacmanX][pacmanY] = DOT; // Leave a dot
        pacmanX = newX;
        pacmanY = newY;
        if (grid[pacmanX][pacmanY] == DOT) {
            score++;
        }
        grid[pacmanX][pacmanY] = PACMAN; // Move Pac-Man
    }
}

void move_ghost() {
    // Simple ghost movement logic: move towards Pac-Man
    if (ghostX < pacmanX) ghostX++;
    else if (ghostX > pacmanX) ghostX--;
    if (ghostY < pacmanY) ghostY++;
    else if (ghostY > pacmanY) ghostY--;

    // If ghost moves to Pac-Man's position, game over
    if (ghostX == pacmanX && ghostY == pacmanY) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
    
    grid[ghostX][ghostY] = GHOST; // Move Ghost
}

int main() {
    initialize_grid();
    while (1) {
        draw_grid();
        if (kbhit()) {
            char input = getch();
            switch (input) {
                case 'w': move_pacman(-1, 0); break; // Up
                case 's': move_pacman(1, 0); break;  // Down
                case 'a': move_pacman(0, -1); break; // Left
                case 'd': move_pacman(0, 1); break;  // Right
                case 'q': exit(0);                    // Quit
            }
        }
        move_ghost();
        usleep(200000); // Game speed adjustment
    }
    return 0;
}