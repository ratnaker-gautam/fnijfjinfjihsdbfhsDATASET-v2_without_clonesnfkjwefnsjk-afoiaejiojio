//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

// Function to generate a random number between 1 and 6
int get_random_number() {
    return (rand() % 6) + 1;
}

// Function to print a surprised message
void surprised(const char* message) {
    printf("OH MY GOSH! %s\n", message);
}

int main() {
    // Create a 10x10 grid of cells
    int grid[MAX_ROWS][MAX_COLS] = {0};

    // Initialize the grid with random numbers
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = get_random_number();
            if (grid[i][j] == 1) {
                surprised("OMG, a 1 appeared!");
            } else if (grid[i][j] == 2) {
                surprised("Whoa, a 2 just showed up!");
            } else if (grid[i][j] == 3) {
                surprised("Oh my gosh, a 3 just popped up!");
            } else if (grid[i][j] == 4) {
                surprised("A 4?! What just happened?!");
            } else if (grid[i][j] == 5) {
                surprised("This is insane, a 5 just appeared!");
            } else if (grid[i][j] == 6) {
                surprised("What just happened?! A 6 just appeared out of nowhere!");
            }
        }
    }

    // Print the grid
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}