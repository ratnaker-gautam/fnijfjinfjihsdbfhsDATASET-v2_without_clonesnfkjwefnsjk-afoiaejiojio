//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 1000
#define MAX_BINGO 5

struct BingoCard {
    int numbers[MAX_CARDS];
    int count;
};

void generateCard(struct BingoCard *card) {
    for (int i = 0; i < MAX_CARDS; i++) {
        card->numbers[i] = rand() % 100;
    }
    card->count = 0;
}

int isBingo(struct BingoCard *card) {
    for (int i = 0; i < MAX_BINGO; i++) {
        if (card->numbers[i] == 0) {
            return 0;
        }
    }
    return 1;
}

void markNumber(struct BingoCard *card, int number) {
    for (int i = 0; i < MAX_CARDS; i++) {
        if (card->numbers[i] == number) {
            card->numbers[i] = 0;
            card->count++;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    struct BingoCard cards[MAX_CARDS];
    for (int i = 0; i < MAX_CARDS; i++) {
        generateCard(&cards[i]);
    }
    int playerCount = rand() % MAX_CARDS;
    for (int i = 0; i < playerCount; i++) {
        int player = rand() % MAX_CARDS;
        printf("Player %d has joined the game!\n", player + 1);
    }
    int currentPlayer = 0;
    int bingoCount = 0;
    while (bingoCount < MAX_CARDS) {
        int number = rand() % 100;
        printf("The number is %d\n", number);
        for (int i = 0; i < playerCount; i++) {
            if (cards[currentPlayer].numbers[number]!= 0) {
                markNumber(&cards[currentPlayer], number);
                if (isBingo(&cards[currentPlayer])) {
                    printf("Player %d has won the game!\n", currentPlayer + 1);
                    bingoCount++;
                }
            }
            currentPlayer = (currentPlayer + 1) % playerCount;
        }
    }
    return 0;
}