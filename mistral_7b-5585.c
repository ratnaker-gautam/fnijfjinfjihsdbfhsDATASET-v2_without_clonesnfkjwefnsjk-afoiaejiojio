//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALLS_NUM 75
#define BINGO_NUM 5

typedef struct {
    int num;
    int state;
} Cell;

typedef struct {
    Cell cells[BOARD_SIZE][BINGO_NUM];
    int cards[BALLS_NUM];
    int cards_num;
} Bingo;

void print_board(Bingo *bingo) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BINGO_NUM; j++) {
            printf("%d%c", bingo->cells[i][j].num, j == BINGO_NUM - 1 ? '\n' : ' ');
        }
    }
}

int main() {
    srand(time(NULL));
    Bingo bingo;
    int i, j, k, bingo_num;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BINGO_NUM; j++) {
            bingo.cells[i][j].num = i * BINGO_NUM + j + 1;
            bingo.cells[i][j].state = 0;
        }
    }

    bingo.cards_num = 0;
    for (k = 0; bingo.cards_num < BALLS_NUM; k++) {
        bingo.cards[bingo.cards_num++] = rand() % (BOARD_SIZE * BINGO_NUM) + 1;
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BINGO_NUM; j++) {
                if (bingo.cells[i][j].num == bingo.cards[bingo.cards_num - 1]) {
                    bingo.cells[i][j].state = 1;
                    break;
                }
            }
            if (j == BINGO_NUM) {
                i--;
                break;
            }
        }
    }

    print_board(&bingo);

    bingo_num = 0;
    for (k = 0; k < bingo.cards_num; k++) {
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BINGO_NUM; j++) {
                if (bingo.cells[i][j].num == bingo.cards[k]) {
                    bingo.cells[i][j].state = 2;
                    bingo_num++;
                    break;
                }
            }
            if (j == BINGO_NUM) {
                i--;
                break;
            }
        }
        if (bingo_num == BINGO_NUM) {
            printf("Bingo!\n");
            break;
        }
        bingo_num = 0;
    }

    print_board(&bingo);

    return 0;
}