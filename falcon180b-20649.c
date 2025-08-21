//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define PAIRS 8

void initBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 'X';
        }
    }
}

void placeCards(char board[ROWS][COLS], int cards[PAIRS][2]) {
    int i;
    for (i = 0; i < PAIRS; i++) {
        board[cards[i][0]][cards[i][1]] = (i + 1) % 9 + 1;
    }
}

int checkMatch(char board[ROWS][COLS], int row, int col) {
    if (board[row][col]!= 'X') {
        return board[row][col] - 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    initBoard(board);
    int cards[PAIRS][2];
    int i, j, k;
    for (i = 0; i < PAIRS; i++) {
        do {
            cards[i][0] = rand() % ROWS;
            cards[i][1] = rand() % COLS;
        } while (board[cards[i][0]][cards[i][1]]!= 'X');
    }
    placeCards(board, cards);
    int moves = 0;
    while (1) {
        system("clear");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
        int choice;
        scanf("%d", &choice);
        if (choice < 1 || choice > 9) {
            printf("Invalid choice.\n");
            continue;
        }
        if (moves % 2 == 0) {
            int row = rand() % ROWS;
            int col = rand() % COLS;
            while (board[row][col]!= 'X') {
                row = rand() % ROWS;
                col = rand() % COLS;
            }
            board[row][col] = 'X';
        } else {
            int row, col;
            if ((row = checkMatch(board, 0, choice - 1))!= 0) {
                board[row][choice - 1] = 'X';
                board[0][col] = row + 1;
            } else if ((col = checkMatch(board, choice - 1, 0))!= 0) {
                board[choice - 1][col] = 'X';
                board[col][0] = choice + 1;
            } else {
                printf("No match.\n");
            }
        }
        moves++;
        if (moves >= PAIRS * 2) {
            break;
        }
    }
    if (moves % 2 == 1) {
        printf("You win!\n");
    } else {
        printf("You lose.\n");
    }
    return 0;
}