//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 10
#define HEIGHT 10
#define GHOST_COUNT 3

char maze[HEIGHT][WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', ' ', '#', '#', '#', '#', 'G', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', ' ', '#', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', 'G', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', 'P', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};

int pacman_x = 8, pacman_y = 1; // Starting position of Pac-Man
int score = 0;

void drawMaze() {
    system("clear"); // Clear the screen, shockingly!
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman_x && y == pacman_y) {
                printf("P "); // Pac-Man representation
            } else {
                printf("%c ", maze[y][x]); // Maze representation
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score); // Show the score
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Look! It's turning off echo!
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1; // There's a key press! Scary but thrilling!
    }

    return 0; // No key press
}

void movePacman(int dx, int dy) {
    int new_x = pacman_x + dx;
    int new_y = pacman_y + dy;

    if (maze[new_y][new_x] != '#' && (maze[new_y][new_x] != 'G')) {
        // You can move! But watch out for ghosts...
        pacman_x = new_x;
        pacman_y = new_y;

        // Collected point
        if (maze[new_y][new_x] == ' ') {
            maze[new_y][new_x] = '.'; // Dot collected
            score++;
        }
    }
}

int main() {
    printf("Welcome to the SHOCKING Pac-Man Game Clone!\n");
    printf("Use WASD to move Pac-Man around the maze.\nAvoid the G for GHOSTS!\n");

    while (1) {
        drawMaze(); // Show the maze and Pac-Man in shocking color!

        if (kbhit()) {
            char move = getchar();
            switch (move) {
                case 'w': movePacman(0, -1); break; // Move up!
                case 's': movePacman(0, 1); break; // Move down!
                case 'a': movePacman(-1, 0); break; // Move left!
                case 'd': movePacman(1, 0); break; // Move right!
                case 'q': exit(0); // Quit the game, but is it really over?
            }
        }
        usleep(100000); // Slowing down the loop for a breath of air!
    }

    return 0; // Might as well return, but who actually leaves?
}