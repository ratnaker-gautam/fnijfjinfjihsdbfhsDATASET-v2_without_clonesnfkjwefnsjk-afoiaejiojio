//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 24
#define ALIVE 'O'
#define DEAD ' '

char world[HEIGHT][WIDTH];
char temp_world[HEIGHT][WIDTH];

void initialize_world() {
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            world[j][i] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void draw_world() {
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            mvaddch(j, i, world[j][i]);
        }
    }
    refresh();
}

int count_alive_neighbors(int x, int y) {
    int count = 0;
    for (int j = -1; j <= 1; j++) {
        for (int i = -1; i <= 1; i++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = (x + i + WIDTH) % WIDTH;
            int newY = (y + j + HEIGHT) % HEIGHT;
            if (world[newY][newX] == ALIVE) count++;
        }
    }
    return count;
}

void update_world() {
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            int alive_neighbors = count_alive_neighbors(i, j);
            if (world[j][i] == ALIVE) {
                temp_world[j][i] = (alive_neighbors < 2 || alive_neighbors > 3) ? DEAD : ALIVE;
            } else {
                temp_world[j][i] = (alive_neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    // Copy temp_world to world
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            world[j][i] = temp_world[j][i];
        }
    }
}

int main() {
    srand(time(NULL));
    initscr();                    // Start ncurses mode
    cbreak();                     // Disable line buffering
    noecho();                     // Don't output typed characters
    curs_set(0);                 // Hide cursor

    initialize_world();

    while (1) {
        clear();                 // Clear the screen
        draw_world();           // Render the world
        update_world();         // Update the world state
        usleep(100000);         // Sleep for 100 ms to control update speed

        // Check for user input
        if (getch() != ERR) {
            break;              // Exit loop on key press
        }
    }

    endwin();                   // End ncurses mode
    return 0;
}