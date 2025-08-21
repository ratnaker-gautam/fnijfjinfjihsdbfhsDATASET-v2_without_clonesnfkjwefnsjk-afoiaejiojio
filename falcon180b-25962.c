//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int num;
    int x;
    int y;
} BINGO_CARD;

void generate_bingo_card(BINGO_CARD* card) {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card->num = rand() % 75 + 1;
            card->x = i;
            card->y = j;
            printf("%2d ", card->num);
        }
        printf("\n");
    }
}

int check_bingo(BINGO_CARD* card) {
    int count = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->num == (i * 5 + j + 1)) {
                count++;
            }
        }
    }
    return count;
}

void play_bingo(BINGO_CARD* card) {
    int count = 0;
    while (count < 25) {
        int num = rand() % 75 + 1;
        int x = rand() % 5;
        int y = rand() % 5;
        if (card->num == num && card->x == x && card->y == y) {
            count++;
        }
    }
}

int main() {
    BINGO_CARD card;
    printf("Welcome to BINGO!\n\n");
    generate_bingo_card(&card);
    int count = check_bingo(&card);
    printf("Your BINGO card:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%2d ", card.num);
        }
        printf("\n");
    }
    play_bingo(&card);
    printf("You won BINGO in %d turns!\n", 25 - count);
    return 0;
}