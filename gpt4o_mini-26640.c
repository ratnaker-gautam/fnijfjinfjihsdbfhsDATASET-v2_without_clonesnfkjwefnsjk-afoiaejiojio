//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 10
#define HEIGHT 10

char maze[HEIGHT][WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', ' ', '#', ' ', '#', '#', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', ' ', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', ' ', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

int pacmanX = 1, pacmanY = 1;

void clearScreen() {
    printf("\033[H\033[J");
}

void drawMaze() {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacmanY && j == pacmanX) {
                printf("P");
            } else {
                printf("%c", maze[i][j]);
            }
        }
        printf("\n");
    }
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

void movePacman(int deltaX, int deltaY) {
    int newX = pacmanX + deltaX;
    int newY = pacmanY + deltaY;
    
    if (maze[newY][newX] != '#') {
        pacmanX = newX;
        pacmanY = newY;
    }
}

int main() {
    char input;
    drawMaze();
    
    while (1) {
        if (kbhit()) {
            input = getchar();
            switch (input) {
                case 'w': movePacman(0, -1); break;
                case 's': movePacman(0, 1); break;
                case 'a': movePacman(-1, 0); break;
                case 'd': movePacman(1, 0); break;
                case 'q': return 0;
                default: break;
            }
            drawMaze();
        }
        usleep(100000); // Sleep for 100ms
    }
    return 0;
}