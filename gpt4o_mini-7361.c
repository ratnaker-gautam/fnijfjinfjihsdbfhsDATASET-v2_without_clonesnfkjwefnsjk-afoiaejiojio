//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define FOOD_COUNT 5
#define GHOST_COUNT 2

char grid[HEIGHT][WIDTH];
int pac_x = 1, pac_y = 1;
int food_x[FOOD_COUNT], food_y[FOOD_COUNT];
int ghost_x[GHOST_COUNT], ghost_y[GHOST_COUNT];
int score = 0;

struct termios original_tio;

void init_game() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = ' ';

    // Place Pac-Man
    grid[pac_y][pac_x] = 'P';

    // Place Food
    srand(time(NULL));
    for (int i = 0; i < FOOD_COUNT; i++) {
        food_x[i] = rand() % (WIDTH - 2) + 1;
        food_y[i] = rand() % (HEIGHT - 2) + 1;
        grid[food_y[i]][food_x[i]] = '.';
    }

    // Place Ghosts
    for (int j = 0; j < GHOST_COUNT; j++) {
        ghost_x[j] = rand() % (WIDTH - 2) + 1;
        ghost_y[j] = rand() % (HEIGHT - 2) + 1;
        grid[ghost_y[j]][ghost_x[j]] = 'G';
    }
}

void display_grid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            putchar(grid[i][j]);
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios new_tio;
    int old_flags = fcntl(STDIN_FILENO, F_GETFL);
    fcntl(STDIN_FILENO, F_SETFL, old_flags | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &original_tio);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

char getch() {
    char buf = 0;
    struct termios new_tio;

    tcgetattr(STDIN_FILENO, &original_tio);
    new_tio = original_tio;
    new_tio.c_lflag &= ~ICANON;
    new_tio.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
    read(STDIN_FILENO, &buf, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &original_tio);
    return (buf);
}

void move_pacman(char direction) {
    grid[pac_y][pac_x] = ' '; // Leave behind the current position
    if (direction == 'w' && pac_y > 0) pac_y--;
    if (direction == 'a' && pac_x > 0) pac_x--;
    if (direction == 's' && pac_y < HEIGHT - 1) pac_y++;
    if (direction == 'd' && pac_x < WIDTH - 1) pac_x++;
    
    // Collect food
    for (int i = 0; i < FOOD_COUNT; i++) {
        if (pac_x == food_x[i] && pac_y == food_y[i]) {
            score++;
            food_x[i] = -1; // Mark food as collected
            food_y[i] = -1;
        }
    }

    // Place Pac-Man at new position
    grid[pac_y][pac_x] = 'P';
}

void move_ghosts() {
    for (int j = 0; j < GHOST_COUNT; j++) {
        grid[ghost_y[j]][ghost_x[j]] = ' '; // Leave behind the current position

        // Randomly move ghost
        int move = rand() % 4;
        if (move == 0 && ghost_y[j] > 0) ghost_y[j]--; // Up
        else if (move == 1 && ghost_y[j] < HEIGHT - 1) ghost_y[j]++; // Down
        else if (move == 2 && ghost_x[j] > 0) ghost_x[j]--; // Left
        else if (move == 3 && ghost_x[j] < WIDTH - 1) ghost_x[j]++; // Right

        // Check for collision with Pac-Man
        if (ghost_x[j] == pac_x && ghost_y[j] == pac_y) {
            printf("\nGame Over! Final Score: %d\n", score);
            exit(0);
        }

        // Place ghost at new position
        grid[ghost_y[j]][ghost_x[j]] = 'G';
    }
}

int main() {
    init_game();
    while (true) {
        display_grid();
        if (kbhit()) {
            char input = getch();
            if (input == 'q') break; // Quit game
            move_pacman(input);
            move_ghosts();
        }
        usleep(100000); // Control the game speed
    }
    return 0;
}