//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#define WIDTH 41
#define HEIGHT 11
#define FACT_MAX 12
#define FACT_MIN 0
int main() {
    int i, j, k, fact_arr[HEIGHT][WIDTH];
    char art[HEIGHT][WIDTH];
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            art[i][j] = ' ';
        }
    }
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fact_arr[i][j] = (rand() % (FACT_MAX - FACT_MIN + 1)) + FACT_MIN;
            if (fact_arr[i][j] < 0) fact_arr[i][j] *= -1;
        }
    }
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (fact_arr[i][j] == 0) {
                art[i][j] = 'O';
                continue;
            }
            double fact = 1;
            for (k = 1; k <= fact_arr[i][j]; k++) {
                fact *= k;
            }
            char num_str[10];
            sprintf(num_str, "%.2f", fact);
            int len = strlen(num_str);
            int pos = (WIDTH - len) / 2;
            for (int m = 0; m < len; m++) {
                art[i][j + m + pos] = num_str[m];
            }
        }
    }
    printf("\033[2J"); // Clear the terminal
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", art[i][j]);
        }
        printf("\n");
    }
    return 0;
}