//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

char bingo_cards[5][5] = {
    {'B', 'I', 'N', 'G', 'O'},
    {'B', 'I', 'N', 'G', 'O'},
    {'B', 'I', 'N', 'G', 'O'},
    {'B', 'I', 'N', 'G', 'O'},
    {'B', 'I', 'N', 'G', 'O'}
};

int main() {
    int i, j, k, num, flag = 0;
    char ch;
    srand(time(NULL));
    printf("Welcome to the Post-Apocalyptic Bingo!\n");
    printf("You have %d cards. Press any key to shuffle the cards.\n", 5);
    getchar();
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            do {
                num = rand() % 25;
            } while (bingo_cards[i][j] == ('A' + num));
            bingo_cards[i][j] = ('A' + num);
        }
    }
    printf("Your cards:\n");
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%c ", bingo_cards[i][j]);
        }
        printf("\n");
    }
    printf("Press any key to start the game.\n");
    getchar();
    int num_called = 0;
    while (num_called < 25) {
        do {
            num = rand() % 25;
        } while (num == 0 || num_called >= 25);
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                if (bingo_cards[i][j] == ('A' + num)) {
                    bingo_cards[i][j] = 'X';
                    num_called++;
                }
            }
        }
        printf("Number %d has been called.\n", num);
        printf("Your cards:\n");
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                printf("%c ", bingo_cards[i][j]);
            }
            printf("\n");
        }
        if (num_called >= 25) {
            printf("Congratulations! You have won the game!\n");
            break;
        }
    }
    return 0;
}