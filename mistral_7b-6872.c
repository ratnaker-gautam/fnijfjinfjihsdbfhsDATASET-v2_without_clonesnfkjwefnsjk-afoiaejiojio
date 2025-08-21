//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_WIDTH 25
#define TABLE_HEIGHT 15
#define MAX_ROLL 6
#define NUM_ROWS 10
#define NUM_COLS 11

typedef struct {
    int value;
    char symbol;
} Cell;

Cell table[NUM_ROWS][NUM_COLS];

void initTable() {
    int i, j, value, symbol;
    srand(time(NULL));

    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            value = rand() % 100 + 1;
            symbol = (value % 10 >= 5) ? '+' : '-';
            table[i][j].value = value;
            table[i][j].symbol = symbol;
        }
    }
}

void printTable() {
    int i, j;

    printf("+");
    for (i = 0; i < TABLE_WIDTH; i++) {
        printf("----");
    }
    printf("+\n");

    for (i = 0; i < NUM_ROWS; i++) {
        printf("|");
        for (j = 0; j < NUM_COLS; j++) {
            printf(" %c |", table[i][j].symbol);
        }
        printf("|\n");

        if (i < NUM_ROWS - 1) {
            printf("+");
            for (j = 0; j < TABLE_WIDTH; j++) {
                printf("----");
            }
            printf("+");
            printf("\n");
        }
    }
}

void rollDice(int* dice1, int* dice2) {
    *dice1 = rand() % MAX_ROLL + 1;
    *dice2 = rand() % MAX_ROLL + 1;
}

int main() {
    int dice1, dice2, row, col;

    initTable();
    printTable();

    while (1) {
        rollDice(&dice1, &dice2);
        printf("You rolled a %d and a %d.\n", dice1, dice2);

        row = dice1 / 2;
        col = dice2 % NUM_COLS;

        if (table[row][col].value >= 50) {
            printf("Congratulations! You have rolled a winning combination. The cell at (%d, %d) contains a '+' symbol.\n", row, col);
            break;
        } else {
            printf("Sorry, you have rolled a losing combination. The cell at (%d, %d) contains a '-' symbol.\n", row, col);
        }

        printTable();
    }

    return 0;
}