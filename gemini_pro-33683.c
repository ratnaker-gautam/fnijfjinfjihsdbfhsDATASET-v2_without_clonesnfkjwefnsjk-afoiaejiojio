//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void prntCard(int card[5][5]) {
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            printf("%3d", card[i][j]);
        }
        putchar('\n');
    }
}

int genNum() {
    static int skip = 0;
    static int num = 1;
    if (skip >= 15) {
        skip = 0;
        num++;
    }
    skip++;
    return num;
}

int main() {
    srand(time(NULL));
    int drawPile[75], card[5][5];
    int drawCount = 0, i, j, r, n, c, b;
    char in;

    for (i = 0; i < 75; ++i) {
        drawPile[i] = i + 1;
    }

    for (i = 0; i < 5; ++i) {
        for (j = 0; j < 5; ++j) {
            r = rand() % (75 - drawCount);
            card[i][j] = drawPile[r];
            drawPile[r] = drawPile[74 - drawCount];
            drawCount++;
        }
    }

    prntCard(card);

    while (drawCount < 75) {
        putchar('\n');
        n = genNum();
        printf("The number called is: %2d\n", n);
        if (!b) {
            for (i = 0; i < 74 - drawCount; ++i) {
                drawPile[i] = drawPile[i + 1];
            }
            drawPile[74 - drawCount] = n;
            drawCount++;
        }
        for (i = 0; i < 5; ++i) {
            for (j = 0; j < 5; ++j) {
                if (card[i][j] == n) {
                    card[i][j] = -1;
                    for (r = 0; r < 5; ++r) {
                        if (card[r][j] == -1)
                            c++;
                    }
                    for (r = 0; r < 5; ++r) {
                        if (card[i][r] == -1)
                            c++;
                    }
                    if (c == 5) {
                        b = 1;
                        prntCard(card);
                        printf("BINGO on %2d\n", n);
                        return 0;
                    }
                }
            }
            c = 0;
        }
        printf("Press any key to continue.");
        scanf("%c", &in);
    }
    prntCard(card);
    printf("No BINGO. Thanks for playing!\n");
    return 0;
}