//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int bingo[5][5] = {
        {1, 2, 3, 4, 5},
        {6, 7, 8, 9, 10},
        {11, 12, 13, 14, 15},
        {16, 17, 18, 19, 20},
        {21, 22, 23, 24, 25}
    };
    int i, j;
    int num1 = 0, num2 = 0, num3 = 0, num4 = 0, num5 = 0;
    char bingo_found = 0;

    // generate a random number
    srand(time(NULL));
    int random_num1 = rand() % 25 + 1;
    int random_num2 = rand() % 25 + 1;
    int random_num3 = rand() % 25 + 1;
    int random_num4 = rand() % 25 + 1;
    int random_num5 = rand() % 25 + 1;

    // check if any of the random numbers match the bingo numbers
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (bingo[i][j] == random_num1 || bingo[i][j] == random_num2 || bingo[i][j] == random_num3 || bingo[i][j] == random_num4 || bingo[i][j] == random_num5) {
                num1++;
                num2++;
                num3++;
                num4++;
                num5++;
                bingo_found = 1;
                break;
            }
        }
        if (bingo_found == 1) {
            break;
        }
    }

    // check if there's a bingo
    if (num1 == 5 || num2 == 5 || num3 == 5 || num4 == 5 || num5 == 5) {
        printf("Bingo!\n");
    } else {
        printf("Not a Bingo\n");
    }

    return 0;
}