//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num = rand() % 10 + 1;
    int i, j;

    // Draws the pyramid
    for (i = 0; i < num; i++) {
        for (j = 0; j < i; j++) {
            printf(" ");
        }
        for (j = 0; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }

    // Prints the fortune
    switch (num) {
        case 1:
            printf("You will have a great day today.\n");
            break;
        case 2:
            printf("You will be successful in your endeavors.\n");
            break;
        case 3:
            printf("You will find love and happiness.\n");
            break;
        case 4:
            printf("You will be wealthy and prosperous.\n");
            break;
        case 5:
            printf("You will be healthy and live a long life.\n");
            break;
        case 6:
            printf("You will be wise and make good decisions.\n");
            break;
        case 7:
            printf("You will be kind and compassionate.\n");
            break;
        case 8:
            printf("You will be brave and courageous.\n");
            break;
        case 9:
            printf("You will be strong and powerful.\n");
            break;
        case 10:
            printf("You will be happy and content.\n");
            break;
    }

    return 0;
}