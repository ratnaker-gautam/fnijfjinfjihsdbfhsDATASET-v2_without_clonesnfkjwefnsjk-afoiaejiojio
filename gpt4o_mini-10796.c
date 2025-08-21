//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define MAX_LEN 100

void init_system();
void draw_fibonacci(int n, int fib[]);
void draw_numbers(int fib[], int length);

int main() {
    int n;
    int fib[MAX_LEN];

    init_system();

    printw("Enter the number of Fibonacci numbers to visualize (max %d): ", MAX_LEN);
    scanw("%d", &n);

    // Validate input
    if (n < 1 || n > MAX_LEN) {
        printw("Invalid input. Please enter a number between 1 and %d.\n", MAX_LEN);
        getch();
        endwin();
        return 1;
    }

    // Initialize Fibonacci series
    fib[0] = 0;
    fib[1] = 1;

    for (int i = 2; i < n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }

    draw_fibonacci(n, fib);
    endwin();
    return 0;
}

void init_system() {
    initscr();              // Start curses mode
    curs_set(FALSE);       // Hide cursor
    start_color();         // Start colors
    init_pair(1, COLOR_CYAN, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_RED, COLOR_BLACK);
    clear();               // Clear the screen
    refresh();             // Refresh screen
    srand(time(NULL));     // Seed random number generator
}

void draw_fibonacci(int n, int fib[]) {
    int x = 5, y = 3;
    
    for (int i = 0; i < n; i++) {
        attron(COLOR_PAIR((i % 3) + 1));
        mvprintw(y + i, x, "Fibonacci #%d: %d", i + 1, fib[i]);
        attroff(COLOR_PAIR((i % 3) + 1));

        // Simulate a cyberpunk neon effect
        usleep(200000); // Sleep for 200 milliseconds
        refresh();

        // Randomly flicker the background
        if (rand() % 3 == 0) {
            int bg_color = rand() % 8;
            if (bg_color % 2 == 0) {
                bkgd(COLOR_PAIR(7)); // Set flashing background
            } else {
                bkgd(COLOR_PAIR(bg_color)); // Random background color
            }
        }
    }

    getch(); // Wait for user input before exiting
}