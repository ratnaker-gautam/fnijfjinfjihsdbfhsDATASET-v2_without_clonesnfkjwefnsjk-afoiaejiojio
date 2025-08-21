//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define DOT '.'
#define PACMAN 'P'
#define GHOST 'G'
#define EMPTY ' '

char maze[HEIGHT][WIDTH] = {
    "###################",
    "#.................#",
    "#.#####.#####.....#",
    "#........#.......#",
    "#.###.###.###.###.#",
    "#.....#.........#.#",
    "#.#####.#########.#",
    "#.........#.......#",
    "###.###.#.#####.###",
    "###################"
};

int pacmanX, pacmanY;
int ghostX, ghostY;
int score = 0;

void initialize_game() {
    pacmanX = 1;
    pacmanY = 1;
    ghostX = 8;
    ghostY = 6;
}

int kbhit(void) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void render() {
    system("clear");
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(i == pacmanY && j == pacmanX) {
                printf("%c", PACMAN);
            } else if(i == ghostY && j == ghostX) {
                printf("%c", GHOST);
            } else {
                printf("%c", maze[i][j]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

void move_pacman(int dx, int dy) {
    int newX = pacmanX + dx;
    int newY = pacmanY + dy;
    
    if(maze[newY][newX] != '#' && maze[newY][newX] != 'G') {
        if(maze[newY][newX] == DOT) {
            score++;
        }
        pacmanX = newX;
        pacmanY = newY;
    }
}

void move_ghost() {
    if(ghostX < pacmanX) ghostX++;
    else if(ghostX > pacmanX) ghostX--;
    
    if(ghostY < pacmanY) ghostY++;
    else if(ghostY > pacmanY) ghostY--;
}

int main() {
    initialize_game();
    while(1) {
        render();
        move_ghost();
        if(ghostX == pacmanX && ghostY == pacmanY) {
            printf("Game Over! Final Score: %d\n", score);
            break;
        }

        if(kbhit()) {
            char input = getchar();
            switch(input) {
                case 'w': move_pacman(0, -1); break; // Up
                case 's': move_pacman(0, 1); break;  // Down
                case 'a': move_pacman(-1, 0); break; // Left
                case 'd': move_pacman(1, 0); break;  // Right
                case 'q': return 0;                   // Quit
                default: break;
            }
        }
        usleep(150000); // Sleep for 150 ms
    }
    return 0;
}