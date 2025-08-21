//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

// Game constants
#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define EMPTY ' '
#define FOOD '.'

// Directions
typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NONE
} Direction;

// Game State
typedef struct {
    int x;
    int y;
    int score;
} Pacman;

char grid[HEIGHT][WIDTH];
Pacman pacman;

// Function declarations
void initialize();
void draw();
void input();
void logic();
void generate_food();
int check_collision(int new_x, int new_y);

int main() {
    initialize();

    while (1) {
        draw();
        input();
        logic();
        usleep(200000); // Game speed
    }

    endwin(); // End ncurses mode
    return 0;
}

void initialize() {
    initscr(); // Start ncurses mode
    noecho();   // Do not echo pressed keys
    cbreak();   // Disable line buffering
    keypad(stdscr, TRUE); // Enable reading arrow keys
    curs_set(0); // Hide cursor

    // Initialize the game grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL; // Walls
            } else {
                grid[i][j] = EMPTY; // Empty spaces
            }
        }
    }

    // Place Pacman initial position
    pacman.x = 1;
    pacman.y = 1;
    pacman.score = 0;

    // Generate the first food
    generate_food();
}

void draw() {
    clear(); // Clear the screen

    // Draw the game grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman.y && j == pacman.x) {
                mvprintw(i, j, "P"); // Draw Pacman
            } else {
                mvprintw(i, j, "%c", grid[i][j]); // Draw grid elements
            }
        }
    }

    mvprintw(HEIGHT, 0, "Score: %d", pacman.score); // Display score
    refresh(); // Refresh the window
}

void input() {
    int ch = getch(); // Get user input
    switch (ch) {
        case KEY_UP:
            pacman.y--;
            break;
        case KEY_DOWN:
            pacman.y++;
            break;
        case KEY_LEFT:
            pacman.x--;
            break;
        case KEY_RIGHT:
            pacman.x++;
            break;
        case 'q':
            endwin(); // Quit the game
            exit(0);
    }
}

void logic() {
    // Check for collision and food consumption
    if (check_collision(pacman.x, pacman.y)) {
        pacman.score++;
        generate_food(); // Generate new food
    }

    // Boundaries check
    if (pacman.x <= 0) pacman.x = 1;
    if (pacman.x >= WIDTH - 1) pacman.x = WIDTH - 2;
    if (pacman.y <= 0) pacman.y = 1;
    if (pacman.y >= HEIGHT - 1) pacman.y = HEIGHT - 2;
}

void generate_food() {
    int food_x, food_y;
    do {
        food_x = rand() % (WIDTH - 2) + 1;
        food_y = rand() % (HEIGHT - 2) + 1;
    } while (grid[food_y][food_x] != EMPTY); // Ensure food is placed on an empty space

    grid[food_y][food_x] = FOOD;
}

int check_collision(int new_x, int new_y) {
    if (grid[new_y][new_x] == FOOD) {
        grid[new_y][new_x] = EMPTY; // Remove food after being consumed
        return 1; // Food was consumed
    }
    return 0; // No food was consumed
}