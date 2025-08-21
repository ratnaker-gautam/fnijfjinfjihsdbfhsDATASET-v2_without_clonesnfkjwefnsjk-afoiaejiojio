//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generateBingoCards(int cards[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            cards[i * size + j] = rand() % 15 + 1;
        }
    }
}

void printBingoCard(int card[], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", card[i * size + j]);
        }
        printf("\n");
    }
}

void playBingo(int cards[], int size, int numbers[]) {
    int bingoCount = 0;
    while (bingoCount < size) {
        int number = numbers[bingoCount];
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (cards[i * size + j] == number) {
                    cards[i * size + j] = 0;
                    printf("Player %d got a bingo!\n", bingoCount + 1);
                    bingoCount++;
                }
            }
        }
    }
}

int main() {
    int cards[100][100];
    int size = 5;
    int players = 10;
    int numbers[75];

    generateBingoCards(numbers, 75);
    for (int i = 0; i < players; i++) {
        generateBingoCards(cards[i], size);
    }

    printf("Let's play some bingo!\n");
    for (int i = 0; i < 75; i++) {
        printf("%d ", numbers[i]);
    }

    playBingo(cards, size, numbers);

    return 0;
}