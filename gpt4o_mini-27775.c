//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define DOT '.'
#define WALL '#'
#define EMPTY ' '
#define PACMAN 'P'
#define GHOST 'G'

char maze[HEIGHT][WIDTH] = {
    "###########",
    "#.....#...#",
    "#.####.#.#.#",
    "#........#.#",
    "###.###.#.#.",
    "#.G...#....#",
    "#.#####.###.",
    "#.........#.",
    "###.######.#",
    "###########"
};

int pac_x = 1, pac_y = 1;
int score = 0;
int ghost_x = 1, ghost_y = 5;

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pac_y && j == pac_x) {
                putchar(PACMAN);
            } else if (i == ghost_y && j == ghost_x) {
                putchar(GHOST);
            } else {
                putchar(maze[i][j]);
            }
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void move_ghost() {
    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    int move = rand() % 4;
    int new_x = ghost_x + directions[move][0];
    int new_y = ghost_y + directions[move][1];
    
    if (maze[new_y][new_x] != WALL) {
        ghost_x = new_x;
        ghost_y = new_y;
    }
}

void move_pacman(int dx, int dy) {
    int new_x = pac_x + dx;
    int new_y = pac_y + dy;

    if (maze[new_y][new_x] != WALL) {
        pac_x = new_x;
        pac_y = new_y;

        if (maze[new_y][new_x] == DOT) {
            score++;
            maze[new_y][new_x] = EMPTY; // Collect the dot
        }
    }
}

int main() {
    srand(time(0));
    while (1) {
        draw();
        if (kbhit()) {
            char ch = getchar();
            switch (ch) {
                case 'w': move_pacman(0, -1); break;
                case 's': move_pacman(0, 1); break;
                case 'a': move_pacman(-1, 0); break;
                case 'd': move_pacman(1, 0); break;
                case 'q': return 0; // Quit the game
            }
        }

        move_ghost();
        
        if (pac_x == ghost_x && pac_y == ghost_y) {
            printf("Game Over! You were caught by the ghost!\n");
            break;
        }

        usleep(200000); // Sleep for 200 milliseconds
    }
    return 0;
}