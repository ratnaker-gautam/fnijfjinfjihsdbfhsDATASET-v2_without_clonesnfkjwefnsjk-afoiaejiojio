//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_bingo_card() {
    int i, j, num;
    srand(time(NULL));

    printf(" 0 1 2 3 4 5 6 7 8 9\n");
    printf("-----------------\n");

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            num = rand() % 15 + 1;
            printf("%d ", num);
        }
        printf("\n");
    }
    printf("-----------------\n");
}

void check_bingo() {
    int i, j, num;
    int bingo_count = 0;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            num = rand() % 15 + 1;
            printf("%d ", num);

            if (num == 1) {
                bingo_count++;
            }
        }
        printf("\n");
    }

    if (bingo_count == 5) {
        printf("BINGO!\n");
    }
}

int main() {
    int i;

    for (i = 0; i < 10; i++) {
        printf("Game %d:\n", i + 1);
        generate_bingo_card();
        check_bingo();
        printf("\n");
    }

    return 0;
}