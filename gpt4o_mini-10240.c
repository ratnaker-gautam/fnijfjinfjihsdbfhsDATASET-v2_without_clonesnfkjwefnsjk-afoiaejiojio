//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: relaxed
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Pacman;

typedef struct {
    int x;
    int y;
} Ghost;

Pacman pacman;
Ghost ghost;
int score = 0;

void initialize();
void draw();
void input();
void logic();
void cleanup();

int main() {
    initialize();
    
    while (1) {
        draw();
        input();
        logic();
        usleep(100000); // Adding a slight delay for game speed
    }

    cleanup();
    return 0;
}

void initialize() {
    initscr(); // Start the ncurses mode
    cbreak(); // Disable line buffering
    noecho(); // Don't echo input
    keypad(stdscr, TRUE); // Enable special keys
    curs_set(0); // Hide the cursor
    nodelay(stdscr, TRUE); // Non-blocking input

    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;

    ghost.x = rand() % WIDTH;
    ghost.y = rand() % HEIGHT;

    srand(time(NULL));
}

void draw() {
    clear();
    for (int i = 0; i < WIDTH + 2; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT + 1, i, "#");
    }
    for (int i = 1; i <= HEIGHT; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH + 1, "#");
    }

    mvprintw(pacman.y + 1, pacman.x + 1, "P"); // Draw Pac-Man
    mvprintw(ghost.y + 1, ghost.x + 1, "G");   // Draw Ghost

    mvprintw(0, 2, "Score: %d", score); // Display score

    refresh(); // Refresh the window
}

void input() {
    int ch = getch();
    switch(ch) {
        case KEY_UP:
            if (pacman.y > 0) pacman.y--;
            break;
        case KEY_DOWN:
            if (pacman.y < HEIGHT - 1) pacman.y++;
            break;
        case KEY_LEFT:
            if (pacman.x > 0) pacman.x--;
            break;
        case KEY_RIGHT:
            if (pacman.x < WIDTH - 1) pacman.x++;
            break;
        case 'q':
            cleanup();
            exit(0);
    }
}

void logic() {
    // Random ghost movement
    int direction = rand() % 4;

    switch(direction) {
        case 0: // Up
            if (ghost.y > 0) ghost.y--;
            break;
        case 1: // Down
            if (ghost.y < HEIGHT - 1) ghost.y++;
            break;
        case 2: // Left
            if (ghost.x > 0) ghost.x--;
            break;
        case 3: // Right
            if (ghost.x < WIDTH - 1) ghost.x++;
            break;
    }

    // Collision detected
    if (pacman.x == ghost.x && pacman.y == ghost.y) {
        score++;
        ghost.x = rand() % WIDTH;
        ghost.y = rand() % HEIGHT;
    }
}

void cleanup() {
    endwin(); // End ncurses mode
}