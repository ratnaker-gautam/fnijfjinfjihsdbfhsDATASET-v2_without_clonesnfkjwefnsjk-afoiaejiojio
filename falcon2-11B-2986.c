//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_CARD_SIZE 5
#define NUMBER_OF_BALLS 75

typedef struct {
    int numbers[BINGO_CARD_SIZE];
    int bingo[BINGO_CARD_SIZE];
} BingoCard;

void drawBall(int *balls) {
    srand(time(NULL));
    int randomNumber = rand() % NUMBER_OF_BALLS;
    while (balls[randomNumber] == 1) {
        randomNumber = rand() % NUMBER_OF_BALLS;
    }
    balls[randomNumber] = 1;
    printf("%d ", randomNumber);
}

void printBingoCard(BingoCard *card) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        printf("%d ", card->numbers[i]);
    }
    printf("\n");
}

void checkBingo(BingoCard *card) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        if (card->bingo[i] == 1) {
            printf("Bingo! Row %d\n", i);
        }
    }
}

int main() {
    int balls[NUMBER_OF_BALLS] = {0};
    BingoCard cards[5] = {
        {0},
        {0},
        {0},
        {0},
        {0}
    };
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            cards[i].numbers[j] = rand() % 75 + 1;
        }
    }
    printBingoCard(cards);
    while (1) {
        drawBall(balls);
        for (int i = 0; i < 5; i++) {
            if (cards[i].numbers[balls[0]] == 1) {
                cards[i].bingo[balls[0]] = 1;
                if (cards[i].bingo[balls[0]] == 5) {
                    checkBingo(cards + i);
                    break;
                }
            }
        }
    }
    return 0;
}