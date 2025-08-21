//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'O'
#define GHOST 'G'
#define FOOD '.'
#define WALL '#'

char maze[HEIGHT][WIDTH + 1] = {
    "####################",
    "#........#.........#",
    "#.#######.#######.###",
    "#.#######.#######.###",
    "#........#.........#",
    "###.#####.#######.###",
    "#........#.........#",
    "####################",
    "###G###.###.###.....#",
    "####################"
};

int pacman_x = 1;
int pacman_y = 1;
int ghost_x = 8;
int ghost_y = 2;
int score = 0;

void printMaze() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", maze[i]);
    }
    printf("Score: %d\n", score);
}

void movePacman(int new_x, int new_y) {
    if (maze[new_y][new_x] != WALL) {
        if (maze[new_y][new_x] == FOOD) {
            score++;
        }
        maze[pacman_y][pacman_x] = ' ';
        pacman_x = new_x;
        pacman_y = new_y;
        maze[pacman_y][pacman_x] = PACMAN;
    }
}

void moveGhost() {
    int delta_x = (pacman_x > ghost_x) ? 1 : -1;
    int delta_y = (pacman_y > ghost_y) ? 1 : -1;

    if (maze[ghost_y + delta_y][ghost_x] != WALL) {
        ghost_y += delta_y;
    } else if (maze[ghost_y][ghost_x + delta_x] != WALL) {
        ghost_x += delta_x;
    }
}

int kbhit() {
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

int main() {
    maze[pacman_y][pacman_x] = PACMAN;
    maze[ghost_y][ghost_x] = GHOST;

    while (1) {
        printMaze();

        // Check for user input
        if (kbhit()) {
            char c = getchar();
            switch (c) {
                case 'w': movePacman(pacman_x, pacman_y - 1); break;
                case 's': movePacman(pacman_x, pacman_y + 1); break;
                case 'a': movePacman(pacman_x - 1, pacman_y); break;
                case 'd': movePacman(pacman_x + 1, pacman_y); break;
                case 'q': exit(0); break;
            }
        }

        // Move ghost
        moveGhost();
        
        // Check for game over condition
        if (pacman_x == ghost_x && pacman_y == ghost_y) {
            printMaze();
            printf("Game Over! Final Score: %d\n", score);
            break;
        }

        usleep(100000);
    }

    return 0;
}