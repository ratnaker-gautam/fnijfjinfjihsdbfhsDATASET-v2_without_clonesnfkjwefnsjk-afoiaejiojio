//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define GRID_SIZE 4
#define TOTAL_PAIRS (GRID_SIZE * GRID_SIZE) / 2
#define MAX_DIGITS 2

typedef struct {
    int number;
    int revealed;
} Card;

Card grid[GRID_SIZE][GRID_SIZE];
int pairs_found = 0;

void initialize_grid() {
    int numbers[TOTAL_PAIRS * 2];
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        numbers[i * 2] = i + 1;
        numbers[i * 2 + 1] = i + 1;
    }

    // Shuffle the card numbers
    for (int i = TOTAL_PAIRS * 2 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Fill the grid with shuffled cards
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].number = numbers[i * GRID_SIZE + j];
            grid[i][j].revealed = 0;
        }
    }
}

void print_grid() {
    printf("\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].revealed) {
                printf("%2d ", grid[i][j].number);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int is_match(int x1, int y1, int x2, int y2) {
    return (grid[x1][y1].number == grid[x2][y2].number);
}

void reveal_card(int x, int y) {
    grid[x][y].revealed = 1;
}

void hide_card(int x, int y) {
    grid[x][y].revealed = 0;
}

int check_game_over() {
    return pairs_found == TOTAL_PAIRS;
}

int main() {
    srand(time(NULL));
    initialize_grid();

    printf("Welcome to the Memory Game!\n");
    printf("Uncover pairs of cards to win!\n");
    print_grid();

    while (!check_game_over()) {
        int x1, y1, x2, y2;

        printf("Enter coordinates of the first card (row and column): ");
        scanf("%d %d", &x1, &y1);
        reveal_card(x1, y1);
        print_grid();

        printf("Enter coordinates of the second card (row and column): ");
        scanf("%d %d", &x2, &y2);
        reveal_card(x2, y2);
        print_grid();

        if (is_match(x1, y1, x2, y2)) {
            printf("It's a match!\n");
            pairs_found++;
        } else {
            printf("Not a match, hiding cards again.\n");
            hide_card(x1, y1);
            hide_card(x2, y2);
        }
    }

    printf("Congratulations! You've found all pairs!\n");
    return 0;
}