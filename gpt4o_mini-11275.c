//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>

#define SIZE 4 // 4x4 grid
#define TOTAL_PAIRS (SIZE * SIZE / 2)

typedef struct {
    int number;
    int revealed;
} Cell;

Cell grid[SIZE][SIZE];

void initialize_grid() {
    int pairs[TOTAL_PAIRS];
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        pairs[i] = i + 1;
    }

    // Randomly shuffle numbers
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        int j = rand() % TOTAL_PAIRS;
        int temp = pairs[i];
        pairs[i] = pairs[j];
        pairs[j] = temp;
    }

    // Fill the grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j].number = pairs[(i * SIZE + j) / 2];
            grid[i][j].revealed = 0;  // Initially, all cells are hidden
        }
    }
}

void draw_grid() {
    clear();
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j].revealed) {
                printw("[%d]", grid[i][j].number);
            } else {
                printw("[ ]");
            }
        }
        printw("\n");
    }
    refresh();
}

int main() {
    srand(time(NULL));
    
    initscr(); // Start ncurses mode
    noecho();  // Don't echo input
    cbreak();  // Disable line buffering
    keypad(stdscr, TRUE); // Enable arrow keys and special keys

    initialize_grid();
    int first_x, first_y, second_x, second_y;
    int first_choice = -1, second_choice = -1;
    int pairs_found = 0;

    while (pairs_found < TOTAL_PAIRS) {
        draw_grid();
        printw("Select the first cell (row, column): ");
        scanw("%d %d", &first_x, &first_y);
        
        if (first_x < 0 || first_x >= SIZE || first_y < 0 || first_y >= SIZE || grid[first_x][first_y].revealed) {
            printw("Invalid selection! Try again.\n");
            continue;
        }
        
        grid[first_x][first_y].revealed = 1; // Show first choice
        draw_grid();
        printw("Select the second cell (row, column): ");
        scanw("%d %d", &second_x, &second_y);
        
        if (second_x < 0 || second_x >= SIZE || second_y < 0 || second_y >= SIZE || grid[second_x][second_y].revealed) {
            grid[first_x][first_y].revealed = 0; // Hide first choice
            printw("Invalid selection! Try again.\n");
            continue;
        }

        grid[second_x][second_y].revealed = 1; // Show second choice
        draw_grid();

        if (grid[first_x][first_y].number == grid[second_x][second_y].number) {
            printw("You found a pair!\n");
            pairs_found++;
        } else {
            printw("Not a match! Try again.\n");
            getch(); // Wait for user input
            grid[first_x][first_y].revealed = 0; // Hide first choice
            grid[second_x][second_y].revealed = 0; // Hide second choice
        }
    }
    
    printw("Congratulations! You've found all pairs!\n");
    getch(); // Wait for user input to exit

    endwin(); // End ncurses mode
    return 0;
}