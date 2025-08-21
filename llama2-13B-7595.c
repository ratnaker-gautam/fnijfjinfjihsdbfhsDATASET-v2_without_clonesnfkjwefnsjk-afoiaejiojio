//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: curious
#include <stdio.h>

int main() {
    int i, j, k, l;
    char pattern[5][5] = {
        {' ', ' ', ' ', ' ', ' '},
        {'/', '\\', '|', '^', '~'},
        {'*', '*', '*', '*', '*'},
        {'*', '*', '*', '*', '*'},
        {'*', '*', '*', '*', '*'}
    };

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%c", pattern[i][j]);
        }
        printf("\n");
    }

    for (k = 0; k < 5; k++) {
        for (l = 0; l < 5; l++) {
            if (k == l) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (i == j) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    for (k = 0; k < 5; k++) {
        for (l = 0; l < 5; l++) {
            if (k == l) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}