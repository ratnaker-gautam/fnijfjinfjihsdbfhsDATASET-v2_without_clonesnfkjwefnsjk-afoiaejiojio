//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int num_rows = 5;
    int num_cols = 5;
    int num_cards = num_rows * num_cols;
    int card[num_cards][num_cols];

    for (int i = 0; i < num_cards; i++) {
        for (int j = 0; j < num_cols; j++) {
            card[i][j] = rand() % 75 + 1;
        }
    }

    printf("Cards:\n");
    for (int i = 0; i < num_cards; i++) {
        for (int j = 0; j < num_cols; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }

    int drawn[5];
    for (int i = 0; i < 5; i++) {
        int num = rand() % 75 + 1;
        while (contains(drawn, num)) {
            num = rand() % 75 + 1;
        }
        drawn[i] = num;
    }

    printf("Drawn:\n");
    for (int i = 0; i < 5; i++) {
        printf("%d ", drawn[i]);
    }
    printf("\n");

    int bingos[5];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < num_cols; j++) {
            if (card[i][j] == drawn[i]) {
                bingos[i] = 1;
            }
        }
    }

    printf("Bingo!\n");
    for (int i = 0; i < 5; i++) {
        if (bingos[i]) {
            printf("Card %d\n", i + 1);
            for (int j = 0; j < num_cols; j++) {
                printf("%d ", card[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}

int contains(int array[], int num) {
    for (int i = 0; i < 5; i++) {
        if (array[i] == num) {
            return 1;
        }
    }
    return 0;
}