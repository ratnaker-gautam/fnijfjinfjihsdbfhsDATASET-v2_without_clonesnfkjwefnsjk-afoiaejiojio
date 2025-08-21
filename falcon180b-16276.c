//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_bingo_card(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

void print_bingo_card(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void play_bingo(int card[5][5], int numbers[75]) {
    int i, j;
    for (i = 0; i < 75; i++) {
        for (j = 0; j < 5; j++) {
            if (numbers[i] == card[j][0]) {
                card[j][0] = 0;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (card[i][j]!= 0) {
                return;
            }
        }
    }
    printf("Bingo!\n");
}

int main() {
    srand(time(NULL));
    int card[5][5], numbers[75];
    generate_bingo_card(card);
    print_bingo_card(card);
    for (int i = 0; i < 75; i++) {
        numbers[i] = rand() % 15 + 1;
    }
    printf("Numbers:\n");
    for (int i = 0; i < 75; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    play_bingo(card, numbers);
    return 0;
}