//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int board[5][5] = {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };

    int calledNumbers[5] = {0};

    int currentNumber = 1;
    int lastNumber = 1;

    while (1) {
        if (currentNumber == 5) {
            if (lastNumber - currentNumber == 0) {
                for (int i = 0; i < 5; i++) {
                    for (int j = 0; j < 5; j++) {
                        if (board[i][j] == currentNumber) {
                            printf("Bingo!\n");
                            return 0;
                        }
                    }
                }
                printf("No bingo this time.\n");
            }
            lastNumber = currentNumber;
            currentNumber = rand() % 5 + 1;
            calledNumbers[0] = currentNumber;
            calledNumbers[1] = currentNumber;
            calledNumbers[2] = currentNumber;
            calledNumbers[3] = currentNumber;
            calledNumbers[4] = currentNumber;
        } else {
            for (int i = 0; i < 5; i++) {
                printf("%d ", currentNumber);
                if (calledNumbers[i] == currentNumber) {
                    printf("called!\n");
                } else {
                    printf("not called!\n");
                }
            }
            currentNumber++;
        }
    }
}