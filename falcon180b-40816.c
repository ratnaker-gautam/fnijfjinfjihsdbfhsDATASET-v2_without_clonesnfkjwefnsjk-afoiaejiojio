//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define TOTAL_CARDS 8
#define MATCH 1
#define NO_MATCH 0

int board[ROWS][COLS] = {0};
int cards[TOTAL_CARDS][2] = {{1, 1}, {1, 2}, {1, 3}, {1, 4}, {2, 1}, {2, 2}, {2, 3}, {2, 4}};
int match_count = 0;
int game_over = 0;

void init() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = cards[rand() % TOTAL_CARDS][0] * 10 + cards[rand() % TOTAL_CARDS][1];
        }
    }
}

void draw_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void flip_card(int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        int card_num = board[row][col] / 10;
        int card_pos = (board[row][col] % 10) - 1;
        int flipped_card = cards[card_num][card_pos * 2 + 1];
        board[row][col] = flipped_card * 10 + (flipped_card + 1) % 10;
        if (game_over) {
            if (flipped_card == cards[card_num][card_pos * 2]) {
                match_count++;
            } else {
                match_count = 0;
                game_over = 0;
            }
        } else {
            if (flipped_card == cards[card_num][card_pos * 2 + 1]) {
                match_count++;
            } else {
                match_count = 0;
            }
        }
    }
}

int check_match() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] / 10!= cards[0][0] || board[i][j] % 10!= cards[0][1]) {
                return NO_MATCH;
            }
        }
    }
    return MATCH;
}

int main() {
    init();
    int choice;
    do {
        draw_board();
        printf("Enter your choice (row col): ");
        scanf("%d %d", &choice, &choice);
        if (choice >= 1 && choice <= 4) {
            flip_card(choice - 1, 0);
            flip_card(choice - 1, 1);
            flip_card(choice - 1, 2);
            flip_card(choice - 1, 3);
        }
    } while (check_match()!= MATCH);
    printf("You win!\n");
    return 0;
}