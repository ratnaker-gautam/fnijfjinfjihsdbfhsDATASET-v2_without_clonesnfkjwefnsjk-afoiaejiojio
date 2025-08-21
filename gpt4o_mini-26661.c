//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define DOT '.'
#define WALL '#'
#define EMPTY ' '

typedef struct {
    int x, y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghost;

struct termios original_terms;

void setup_terminal() {
    tcgetattr(0, &original_terms);
    struct termios new_terms = original_terms;
    new_terms.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &new_terms);
    system("clear");
}

void reset_terminal() {
    tcsetattr(0, TCSANOW, &original_terms);
}

void init_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL;
            } else {
                grid[i][j] = DOT;
            }
        }
    }
    pacman.x = 1; pacman.y = 1; grid[pacman.y][pacman.x] = PACMAN;
    ghost.x = WIDTH - 2; ghost.y = HEIGHT - 2; grid[ghost.y][ghost.x] = GHOST;
}

void draw_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    int old_flags = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, old_flags | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, old_flags);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_pacman(char direction) {
    grid[pacman.y][pacman.x] = EMPTY;
    if (direction == 'w' && grid[pacman.y - 1][pacman.x] != WALL) pacman.y--;
    if (direction == 's' && grid[pacman.y + 1][pacman.x] != WALL) pacman.y++;
    if (direction == 'a' && grid[pacman.y][pacman.x - 1] != WALL) pacman.x--;
    if (direction == 'd' && grid[pacman.y][pacman.x + 1] != WALL) pacman.x++;
    grid[pacman.y][pacman.x] = PACMAN;

    // Check for dot consumption
    if (grid[pacman.y][pacman.x] == DOT) {
        grid[pacman.y][pacman.x] = EMPTY;
    }
}

void move_ghost() {
    if (pacman.x > ghost.x && grid[ghost.y][ghost.x + 1] != WALL) {
        ghost.x++;
    } else if (pacman.x < ghost.x && grid[ghost.y][ghost.x - 1] != WALL) {
        ghost.x--;
    }
    if (pacman.y > ghost.y && grid[ghost.y + 1][ghost.x] != WALL) {
        ghost.y++;
    } else if (pacman.y < ghost.y && grid[ghost.y - 1][ghost.x] != WALL) {
        ghost.y--;
    }
}

int main() {
    setup_terminal();
    init_grid();

    while (1) {
        draw_grid();
        usleep(100000); // Sleep for 100 ms
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'q') break;
            move_pacman(ch);
        }
        move_ghost();
        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            printf("Game Over! You were caught by the ghost.\n");
            break;
        }
    }

    reset_terminal();
    return 0;
}