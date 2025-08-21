//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_GHOSTS 2

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_x[NUM_GHOSTS], ghost_y[NUM_GHOSTS];

struct termios orig_term_attr;

void init_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    pacman_x = 1;
    pacman_y = 1;
    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghost_x[i] = rand() % (WIDTH - 2) + 1;
        ghost_y[i] = rand() % (HEIGHT - 2) + 1;
        grid[ghost_y[i]][ghost_x[i]] = 'G';
    }
    grid[pacman_y][pacman_x] = 'P';
}

void draw_grid() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        printf("#");
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("#\n");
    }
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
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
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void move_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        int move_dir = rand() % 4; // 0: up, 1: down, 2: left, 3: right
        grid[ghost_y[i]][ghost_x[i]] = ' '; // Clear old position
        if (move_dir == 0 && ghost_y[i] > 0) ghost_y[i]--;      // up
        else if (move_dir == 1 && ghost_y[i] < HEIGHT - 1) ghost_y[i]++; // down
        else if (move_dir == 2 && ghost_x[i] > 0) ghost_x[i]--;  // left
        else if (move_dir == 3 && ghost_x[i] < WIDTH - 1) ghost_x[i]++; // right
        grid[ghost_y[i]][ghost_x[i]] = 'G'; // Draw new position
    }
}

void cleanup() {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_term_attr);
}

int main() {
    // Store original terminal attributes
    tcgetattr(STDIN_FILENO, &orig_term_attr);
    atexit(cleanup);

    init_game();
    while (1) {
        draw_grid();
        if (kbhit()) {
            char ch = getchar();
            grid[pacman_y][pacman_x] = ' '; // Clear old position
            if (ch == 'w' && pacman_y > 0) pacman_y--; // Move up
            else if (ch == 's' && pacman_y < HEIGHT - 1) pacman_y++; // Move down
            else if (ch == 'a' && pacman_x > 0) pacman_x--; // Move left
            else if (ch == 'd' && pacman_x < WIDTH - 1) pacman_x++; // Move right
            grid[pacman_y][pacman_x] = 'P'; // Draw new position
        }

        move_ghosts();

        // Check for collision with ghost
        for (int i = 0; i < NUM_GHOSTS; i++) {
            if (ghost_x[i] == pacman_x && ghost_y[i] == pacman_y) {
                printf("Game Over! You were caught by a ghost!\n");
                return 0;
            }
        }

        usleep(100000); // Sleep for a short period
    }
}