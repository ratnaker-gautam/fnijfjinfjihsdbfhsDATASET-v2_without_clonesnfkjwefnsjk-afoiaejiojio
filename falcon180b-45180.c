//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10
#define MAX_ATTEMPTS 3

typedef struct {
    int value;
    int attempts;
    int isGuessed;
} cell;

void initBoard(cell board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            board[i][j].value = rand() % 100;
            board[i][j].attempts = 0;
            board[i][j].isGuessed = 0;
        }
    }
}

void printBoard(cell board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (board[i][j].isGuessed) {
                printf("%d ", board[i][j].value);
            } else {
                printf("? ");
            }
        }
        printf("\n");
    }
}

void checkWin(cell board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (!board[i][j].isGuessed) {
                return;
            }
        }
    }
    printf("You win!\n");
}

int main() {
    srand(time(NULL));
    cell board[MAX_SIZE][MAX_SIZE];
    initBoard(board);
    printBoard(board);

    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        int x, y;
        printf("Enter the coordinates of the cell you want to guess: ");
        scanf("%d%d", &x, &y);

        if (board[x][y].isGuessed) {
            printf("You already guessed this cell.\n");
        } else if (x < 0 || x >= MAX_SIZE || y < 0 || y >= MAX_SIZE) {
            printf("Invalid coordinates.\n");
        } else {
            attempts++;
            int guess;
            printf("Enter your guess: ");
            scanf("%d", &guess);

            if (guess == board[x][y].value) {
                board[x][y].isGuessed = 1;
                printf("Congratulations! You guessed correctly.\n");
            } else {
                board[x][y].attempts++;
                printf("Sorry, your guess is incorrect. You have %d attempts left.\n", MAX_ATTEMPTS - attempts);
            }
        }
        printBoard(board);
        checkWin(board);
    }

    return 0;
}