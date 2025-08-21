//Falcon-180B DATASET v1.0 Category: Table Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_SIZE 10

int table[TABLE_SIZE][TABLE_SIZE];

void init_table() {
    int i, j;
    for (i = 0; i < TABLE_SIZE; i++) {
        for (j = 0; j < TABLE_SIZE; j++) {
            table[i][j] = -1;
        }
    }
}

void print_table() {
    int i, j;
    for (i = 0; i < TABLE_SIZE; i++) {
        for (j = 0; j < TABLE_SIZE; j++) {
            printf("%4d ", table[i][j]);
        }
        printf("\n");
    }
}

int check_winner() {
    int i, j;
    for (i = 0; i < TABLE_SIZE; i++) {
        for (j = 0; j < TABLE_SIZE; j++) {
            if (table[i][j] == -1) {
                continue;
            }
            if ((i == 0 && j == 0) || (i == 0 && j == TABLE_SIZE - 1) ||
                (i == TABLE_SIZE - 1 && j == 0) || (i == TABLE_SIZE - 1 && j == TABLE_SIZE - 1)) {
                return table[i][j];
            }
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));

    init_table();

    int player = 1;
    while (1) {
        int x, y;
        printf("Player %d's turn:\n", player);
        printf("Enter your move (row col): ");
        scanf("%d %d", &x, &y);
        if (x < 0 || x >= TABLE_SIZE || y < 0 || y >= TABLE_SIZE || table[x][y]!= -1) {
            printf("Invalid move. Try again.\n");
            continue;
        }
        table[x][y] = player;
        player = (player == 1)? 2 : 1;
        if (check_winner()!= -1) {
            printf("Player %d wins!\n", check_winner());
            break;
        }
    }

    print_table();

    return 0;
}