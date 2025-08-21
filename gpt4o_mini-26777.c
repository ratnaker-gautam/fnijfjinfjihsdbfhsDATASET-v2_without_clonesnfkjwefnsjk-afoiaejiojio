//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define EMPTY ' '
#define WALL '#'
#define FOOD '.'
#define PACMAN 'P'
#define GHOST 'G'
#define NUM_GHOSTS 1

typedef struct {
    int x, y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghosts[NUM_GHOSTS];
int score = 0;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL;
            } else {
                grid[i][j] = (rand() % 10 < 2) ? FOOD : EMPTY; // 20% chance of food
            }
        }
    }
    pacman.x = 1;
    pacman.y = 1;
    grid[pacman.y][pacman.x] = PACMAN;

    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].x = (rand() % (WIDTH - 2)) + 1;
        ghosts[i].y = (rand() % (HEIGHT - 2)) + 1;
        grid[ghosts[i].y][ghosts[i].x] = GHOST;
    }
}

void display_grid() {
    system("clear");  // For Linux, clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

int kbhit(void) { // Wait for keyboard hit
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_pacman(char direction) {
    int new_x = pacman.x;
    int new_y = pacman.y;

    if (direction == 'w') new_y--;
    else if (direction == 's') new_y++;
    else if (direction == 'a') new_x--;
    else if (direction == 'd') new_x++;

    if (grid[new_y][new_x] != WALL) {
        if (grid[new_y][new_x] == FOOD) {
            score++;
        }
        grid[pacman.y][pacman.x] = EMPTY;
        pacman.x = new_x;
        pacman.y = new_y;
        grid[pacman.y][pacman.x] = PACMAN;
    }
}

void move_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        int dx = (pacman.x > ghosts[i].x) ? 1 : (pacman.x < ghosts[i].x) ? -1 : 0;
        int dy = (pacman.y > ghosts[i].y) ? 1 : (pacman.y < ghosts[i].y) ? -1 : 0;

        if (grid[ghosts[i].y + dy][ghosts[i].x + dx] != WALL) {
            grid[ghosts[i].y][ghosts[i].x] = EMPTY;
            ghosts[i].x += dx;
            ghosts[i].y += dy;
            grid[ghosts[i].y][ghosts[i].x] = GHOST;
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();

    while (1) {
        display_grid();
        if (kbhit()) {
            char input = kbhit();
            if (input == 'q') break; // 'q' to quit
            move_pacman(input);
            move_ghosts();
        }
        usleep(200000); // Sleep for 200ms
    }

    printf("Game Over! Your final score was: %d\n", score);
    return 0;
}