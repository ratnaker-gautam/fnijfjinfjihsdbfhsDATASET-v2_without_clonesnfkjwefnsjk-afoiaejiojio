//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4
#define TOTAL_PAIRS (SIZE * SIZE) / 2

char symbols[] = {'!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '-', '=', '+', '~', '`', '<', '>'};
char board[SIZE][SIZE];
char revealed[SIZE][SIZE];
bool matched[SIZE][SIZE];

void initialize_board() {
    int index = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (index < TOTAL_PAIRS) {
                board[i][j] = symbols[index / 2];
                index++;
            } else {
                board[i][j] = ' ';
            }
        }
    }

    // Shuffle the symbols
    for (int i = 0; i < SIZE * SIZE; i++) {
        int random_index = rand() % (SIZE * SIZE);
        char temp = board[i / SIZE][i % SIZE];
        board[i / SIZE][i % SIZE] = board[random_index / SIZE][random_index % SIZE];
        board[random_index / SIZE][random_index % SIZE] = temp;
    }

    // Initialize revealed and matched arrays
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            revealed[i][j] = ' ';
            matched[i][j] = false;
        }
    }
}

void print_board() {
    printf("\nCurrent Board State:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (matched[i][j]) {
                printf(" %c ", board[i][j]);
            } else {
                printf(" _ ");
            }
        }
        printf("\n");
    }
}

bool is_match(int x1, int y1, int x2, int y2) {
    return board[x1][y1] == board[x2][y2];
}

bool all_matched() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (!matched[i][j])
                return false;
    return true;
}

void play_game() {
    int x1, y1, x2, y2;
    int turns = 0;

    while (!all_matched()) {
        print_board();
        printf("Pick first card (row col): ");
        scanf("%d %d", &x1, &y1);
        revealed[x1][y1] = board[x1][y1];

        print_board();
        printf("Pick second card (row col): ");
        scanf("%d %d", &x2, &y2);
        revealed[x2][y2] = board[x2][y2];

        if (is_match(x1, y1, x2, y2)) {
            printf("You found a match (%c)!\n", board[x1][y1]);
            matched[x1][y1] = true;
            matched[x2][y2] = true;
        } else {
            printf("Not a match! Try again.\n");
            revealed[x1][y1] = ' ';
            revealed[x2][y2] = ' ';
        }
        turns++;
    }

    print_board();
    printf("Congratulations! You've matched all pairs in %d turns!\n", turns);
}

int main() {
    srand(time(NULL));
    initialize_board();
    play_game();
    return 0;
}