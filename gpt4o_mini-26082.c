//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4
#define PAIR_SIZE 8

char* themes[PAIR_SIZE] = {
    "❤️", "💖", "💞", "💕", 
    "💌", "🌹", "💑", "🌷"
};

char grid[SIZE][SIZE];
char revealed[SIZE][SIZE];
int pairs_found = 0;
int total_pairs = PAIR_SIZE;

void initialize_game() {
    int index[PAIR_SIZE * 2] = {0};

    // Populate the grid with paired symbols
    for(int i = 0; i < total_pairs; i++) {
        index[i] = i;
        index[i + total_pairs] = i; // duplicate for pairing
    }

    // Shuffle Symbols
    for(int i = 0; i < PAIR_SIZE * 2; i++) {
        int j = rand() % (PAIR_SIZE * 2);
        int temp = index[i];
        index[i] = index[j];
        index[j] = temp;
    }

    // Creating game grid
    int k = 0;
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            grid[i][j] = themes[index[k++]];
            revealed[i][j] = ' ';
        }
    }
}

void display_grid() {
    printf("\nCurrent Grid:\n");
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if (revealed[i][j] == ' ') {
                printf("[ ] ");
            } else {
                printf("[%s] ", revealed[i][j]);
            }
        }
        printf("\n");
    }
}

int is_match(int x1, int y1, int x2, int y2) {
    return grid[x1][y1] == grid[x2][y2];
}

void reveal(int x, int y) {
    revealed[x][y] = grid[x][y];
}

void hide(int x, int y) {
    revealed[x][y] = ' ';
}

void romantic_flair() {
    printf("Love is a game we can play...\n");
    printf("But only if you dare, my dear...\n");
    printf("Unveil the secrets hidden in the heart...\n");
    printf("Find the pairs, before we drift apart...\n");
}

int main() {
    srand(time(NULL));
    initialize_game();
    romantic_flair();

    int first_x, first_y, second_x, second_y;

    while (pairs_found < total_pairs) {
        display_grid();

        printf("Choose first card (row and column): ");
        scanf("%d %d", &first_x, &first_y);
        reveal(first_x, first_y);
        display_grid();

        printf("Choose second card (row and column): ");
        scanf("%d %d", &second_x, &second_y);
        reveal(second_x, second_y);
        display_grid();

        if (is_match(first_x, first_y, second_x, second_y)) {
            printf("A beautiful match! You found a pair!\n");
            pairs_found++;
        } else {
            printf("Not a match. But love never gives up...\n");
            hide(first_x, first_y);
            hide(second_x, second_y);
        }
    }

    printf("Congratulations, my love! You've revealed all the pairs!\n");
    printf("You've unlocked the secrets of my heart!\n");

    return 0;
}