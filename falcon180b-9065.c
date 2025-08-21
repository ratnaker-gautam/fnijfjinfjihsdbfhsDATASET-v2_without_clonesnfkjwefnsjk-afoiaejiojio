//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define PAIRS 8

int board[ROWS][COLS];
int pair[PAIRS][2];
int pair_count = 0;

void generate_board() {
    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 20 + 1;
        }
    }

    for (int i = 0; i < PAIRS; i++) {
        pair[i][0] = rand() % ROWS;
        pair[i][1] = rand() % COLS;
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int check_pair(int x, int y) {
    for (int i = 0; i < pair_count; i++) {
        if (pair[i][0] == x && pair[i][1] == y) {
            return 1;
        }
    }
    return 0;
}

void hide_pair(int x, int y) {
    board[x][y] = 0;
    pair_count++;
}

int main() {
    generate_board();
    printf("Initial board:\n");
    print_board();

    int x, y, matches = 0;

    while (matches < PAIRS) {
        printf("Enter the coordinates of a card to flip: ");
        scanf("%d %d", &x, &y);

        if (check_pair(x, y)) {
            matches++;
            printf("Match!\n");
            hide_pair(x, y);
        } else {
            printf("No match.\n");
            int card;
            do {
                card = rand() % 20 + 1;
            } while (card == board[x][y]);
            board[x][y] = card;
        }

        printf("Current board:\n");
        print_board();
    }

    printf("You found all %d pairs in %d moves.\n", PAIRS, matches);

    return 0;
}