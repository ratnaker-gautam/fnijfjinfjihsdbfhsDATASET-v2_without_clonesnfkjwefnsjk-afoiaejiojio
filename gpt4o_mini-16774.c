//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define FOOD '.'
#define EMPTY ' '
#define MAX_GHOSTS 3 

char maze[HEIGHT][WIDTH] = {
    "###################",
    "#.................#",
    "#.#####.#######..G#",
    "#.....P.........G.#",
    "#####.#######G#####",
    "#.................#",
    "###################",
};

int pacmanX = 3, pacmanY = 3, score = 0;

struct ghost {
    int x, y;
};

struct ghost ghosts[MAX_GHOSTS];
int ghostCount = 0;

struct termios orig_termios;

void setupTermios() {
    tcgetattr(0, &orig_termios);
    struct termios new_termios = orig_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &new_termios);
}

void resetTermios() {
    tcsetattr(0, TCSANOW, &orig_termios);
}

void drawMaze() {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacmanX && y == pacmanY) putchar(PACMAN);
            else if (maze[y][x] == GHOST) putchar(GHOST);
            else if (maze[y][x] == FOOD) putchar(FOOD);
            else putchar(maze[y][x]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

int getch() {
    int c = getchar();
    return (c);
}

void moveGhosts() {
    for (int i = 0; i < ghostCount; i++) {
        int direction = rand() % 4;
        int newX = ghosts[i].x;
        int newY = ghosts[i].y;

        if (direction == 0 && maze[newY - 1][newX] != '#') newY--; // Up
        else if (direction == 1 && maze[newY + 1][newX] != '#') newY++; // Down
        else if (direction == 2 && maze[newY][newX - 1] != '#') newX--; // Left
        else if (direction == 3 && maze[newY][newX + 1] != '#') newX++; // Right

        ghosts[i].x = newX;
        ghosts[i].y = newY;
    }
}

bool checkCollision() {
    for (int i = 0; i < ghostCount; i++) {
        if (ghosts[i].x == pacmanX && ghosts[i].y == pacmanY) 
            return true;    
    }
    return false;
}

void gatherFood() {
    if (maze[pacmanY][pacmanX] == FOOD) {
        score++;
        maze[pacmanY][pacmanX] = EMPTY;
    }
}

int main() {
    setupTermios();
    srand(time(NULL));

    // Initialize ghosts
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].x = 16; // Give initial positions for ghosts
        ghosts[i].y = 4 + i;
        ghostCount++;
    }
    
    char userInput;
    while (true) {
        drawMaze();
        userInput = getch();
        
        if (userInput == 'q') break; // Quit condition
        if (userInput == 'w' && maze[pacmanY - 1][pacmanX] != '#') pacmanY--; // Up
        else if (userInput == 's' && maze[pacmanY + 1][pacmanX] != '#') pacmanY++; // Down
        else if (userInput == 'a' && maze[pacmanY][pacmanX - 1] != '#') pacmanX--; // Left
        else if (userInput == 'd' && maze[pacmanY][pacmanX + 1] != '#') pacmanX++; // Right
        
        gatherFood();
        moveGhosts();
        
        if (checkCollision()) {
            drawMaze();
            printf("Game Over! Final Score: %d\n", score);
            break;
        }

        usleep(200000); // Sleep for a while
    }

    resetTermios();
    return 0;
}