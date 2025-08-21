//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 4
#define PACMAN 'P'
#define GHOST 'G'
#define FOOD '.'
#define WALL '#'
#define EMPTY ' '

char maze[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_x[GHOSTS], ghost_y[GHOSTS];
int score = 0;
int game_over = 0;

void setup() {
    // Fill maze with walls and empty spaces
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = EMPTY;
            }
        }
    }

    // Place Pac-Man
    pacman_x = 1;
    pacman_y = 1;
    maze[pacman_y][pacman_x] = PACMAN;

    // Place food
    for (int i = 0; i < 10; i++) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        if (maze[y][x] == EMPTY) {
            maze[y][x] = FOOD;
        }
    }

    // Place ghosts
    for (int i = 0; i < GHOSTS; i++) {
        ghost_x[i] = rand() % (WIDTH - 2) + 1;
        ghost_y[i] = rand() % (HEIGHT - 2) + 1;
        while (maze[ghost_y[i]][ghost_x[i]] != EMPTY) {
            ghost_x[i] = rand() % (WIDTH - 2) + 1;
            ghost_y[i] = rand() % (HEIGHT - 2) + 1;
        }
        maze[ghost_y[i]][ghost_x[i]] = GHOST;
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", maze[y][x]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
    if (game_over) {
        printf("Game Over! Final Score: %d\n", score);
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

void move_ghosts() {
    for (int i = 0; i < GHOSTS; i++) {
        int dx = (rand() % 3) - 1; // Random move to the right, left or stay
        int dy = (rand() % 3) - 1; // Random move up, down or stay
        int new_x = ghost_x[i] + dx;
        int new_y = ghost_y[i] + dy;

        if (maze[new_y][new_x] != WALL && maze[new_y][new_x] != GHOST) {
            maze[ghost_y[i]][ghost_x[i]] = EMPTY; // Clear old position
            ghost_x[i] = new_x;
            ghost_y[i] = new_y;
            maze[ghost_y[i]][ghost_x[i]] = GHOST; // Set new position
        }
    }
}

void move_pacman(char direction) {
    int new_x = pacman_x, new_y = pacman_y;

    if (direction == 'w') new_y--;
    if (direction == 's') new_y++;
    if (direction == 'a') new_x--;
    if (direction == 'd') new_x++;

    if (maze[new_y][new_x] != WALL) {
        if (maze[new_y][new_x] == FOOD) {
            score++;
        }
        maze[pacman_y][pacman_x] = EMPTY; // Clear old position
        pacman_x = new_x;
        pacman_y = new_y;
        maze[pacman_y][pacman_x] = PACMAN; // Set new position
    }

    for (int i = 0; i < GHOSTS; i++) {
        if (ghost_x[i] == pacman_x && ghost_y[i] == pacman_y) {
            game_over = 1; // Ghost caught Pac-Man
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    setup();

    while (!game_over) {
        draw();
        if (kbhit()) {
            char direction = getchar();
            if (direction == 'q') break; // Exit game
            move_pacman(direction);
        }
        move_ghosts();
        usleep(200000);
    }

    return 0;
}