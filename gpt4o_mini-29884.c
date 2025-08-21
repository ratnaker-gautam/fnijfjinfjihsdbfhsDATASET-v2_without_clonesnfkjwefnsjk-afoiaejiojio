//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST 'G'
#define PACMAN 'P'
#define DOT '.'
#define WALL '#'
#define EMPTY ' '

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int score = 0;

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL;
            } else {
                grid[i][j] = DOT;
            }
        }
    }
    pacman_x = HEIGHT / 2;
    pacman_y = WIDTH / 2;
    grid[pacman_x][pacman_y] = PACMAN;
}

void displayGrid() {
    system("clear"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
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

void movePacman(char direction) {
    grid[pacman_x][pacman_y] = EMPTY;
    if (direction == 'w' && grid[pacman_x - 1][pacman_y] != WALL) {
        pacman_x--;
    } else if (direction == 's' && grid[pacman_x + 1][pacman_y] != WALL) {
        pacman_x++;
    } else if (direction == 'a' && grid[pacman_x][pacman_y - 1] != WALL) {
        pacman_y--;
    } else if (direction == 'd' && grid[pacman_x][pacman_y + 1] != WALL) {
        pacman_y++;
    }

    if (grid[pacman_x][pacman_y] == DOT) {
        score++;
    }
    grid[pacman_x][pacman_y] = PACMAN;
}

int main() {
    initGrid();
    displayGrid();
    
    while (1) {
        if (kbhit()) {
            char input = getchar();
            if (input == 'q') {
                break;  // Quit the game
            }
            movePacman(input);
            displayGrid();
        }
        usleep(100000); // Sleep for 100 ms
    }
    
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}