//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define FOOD '.'
#define WALL '#'
#define EMPTY ' '

typedef struct {
    int x, y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghost;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL; // borders
            } else {
                grid[i][j] = (rand() % 10 < 2) ? WALL : FOOD; // random walls and food
            }
        }
    }
    pacman.x = 1; pacman.y = 1; // Initial position of Pac-Man
    ghost.x = WIDTH - 2; ghost.y = HEIGHT - 2; // Initial position of Ghost
    grid[pacman.y][pacman.x] = PACMAN;
    grid[ghost.y][ghost.x] = GHOST;
}

void print_grid() {
    system("clear"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int get_char() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_pacman(char direction) {
    grid[pacman.y][pacman.x] = EMPTY; // clear current position
    if (direction == 'w' && grid[pacman.y - 1][pacman.x] != WALL) {
        pacman.y--; // move up
    } else if (direction == 's' && grid[pacman.y + 1][pacman.x] != WALL) {
        pacman.y++; // move down
    } else if (direction == 'a' && grid[pacman.y][pacman.x - 1] != WALL) {
        pacman.x--; // move left
    } else if (direction == 'd' && grid[pacman.y][pacman.x + 1] != WALL) {
        pacman.x++; // move right
    }

    if (grid[pacman.y][pacman.x] == FOOD) {
        printf("Yum! Food eaten!\n");
    }

    grid[pacman.y][pacman.x] = PACMAN; // update position
}

void move_ghost() {
    grid[ghost.y][ghost.x] = EMPTY; // clear ghost position
    if (pacman.x < ghost.x && grid[ghost.y][ghost.x - 1] != WALL) {
        ghost.x--; // move left
    } else if (pacman.x > ghost.x && grid[ghost.y][ghost.x + 1] != WALL) {
        ghost.x++; // move right
    } else if (pacman.y < ghost.y && grid[ghost.y - 1][ghost.x] != WALL) {
        ghost.y--; // move up
    } else if (pacman.y > ghost.y && grid[ghost.y + 1][ghost.x] != WALL) {
        ghost.y++; // move down
    }
    grid[ghost.y][ghost.x] = GHOST; // update position
}

int main() {
    srand(time(NULL));
    initialize_grid();
    char direction;

    while (1) {
        print_grid();
        if (grid[pacman.y][pacman.x] == GHOST) {
            printf("Caught by a ghost! Game Over!\n");
            break;
        }

        direction = get_char();
        move_pacman(direction);
        move_ghost();
        usleep(200000); // Delay for game speed
    }

    return 0;
}