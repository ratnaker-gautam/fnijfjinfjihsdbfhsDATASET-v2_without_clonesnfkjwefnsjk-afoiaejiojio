//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define EMPTY ' '
#define WALL '#'
#define FOOD '.'
#define GHOST 'G'
#define PACMAN 'P'

typedef struct {
    int x, y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghost;
int score;

void setup() {
    memset(grid, EMPTY, sizeof(grid));
    
    // Create walls
    for (int i = 0; i < HEIGHT; i++) {
        grid[i][0] = WALL;
        grid[i][WIDTH - 1] = WALL;
    }
    for (int j = 0; j < WIDTH; j++) {
        grid[0][j] = WALL;
        grid[HEIGHT - 1][j] = WALL;
    }
    
    // Create food
    grid[2][2] = FOOD;
    grid[4][4] = FOOD;
    
    // Place Pac-Man and Ghost
    pacman.x = 1; pacman.y = 1;
    ghost.x = 3; ghost.y = 3;
    
    score = 0;
}

void print_grid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman.y && j == pacman.x) {
                printf("%c", PACMAN);
            } else if (i == ghost.y && j == ghost.x) {
                printf("%c", GHOST);
            } else {
                printf("%c", grid[i][j]);
            }
        }
        printf("\n");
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
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void input() {
    if (kbhit()) {
        char ch = getchar();
        Position next = pacman;

        if (ch == 'w') next.y--;
        else if (ch == 's') next.y++;
        else if (ch == 'a') next.x--;
        else if (ch == 'd') next.x++;

        // Collision Detection
        if (grid[next.y][next.x] != WALL) {
            pacman = next;

            // Check for Food
            if (grid[pacman.y][pacman.x] == FOOD) {
                score++;
                grid[pacman.y][pacman.x] = EMPTY;  // Remove food
            }
        }
    }
}

void move_ghost() {
    if (pacman.x > ghost.x) ghost.x++;
    else if (pacman.x < ghost.x) ghost.x--;
    
    if (pacman.y > ghost.y) ghost.y++;
    else if (pacman.y < ghost.y) ghost.y--;
}

int main() {
    setup();
    while (1) {
        print_grid();
        input();
        move_ghost();

        // Game Over Condition (Ghost catches Pac-Man)
        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            print_grid();
            printf("Game Over! Final Score: %d\n", score);
            break;
        }
        usleep(150000);
    }
    return 0;
}