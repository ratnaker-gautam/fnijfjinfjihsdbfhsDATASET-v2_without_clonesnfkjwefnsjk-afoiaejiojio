//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BITS 32

int main() {
    int binary[BITS], guess, decimal = 0, attempts = 5;
    char binary_str[BITS * 3 + 1];

    srand(time(NULL));

    while (attempts > 0) {
        for (int i = 0; i < BITS; i++) {
            binary[i] = rand() % 2;
        }

        itob(binary, binary_str, BITS);
        printf("\nYour mystery binary number is: %s", binary_str);

        scanf("%d", &guess);

        if (guess == decimal) {
            printf("\nCongratulations! You've guessed the mystery decimal number correctly.\n");
            return 0;
        } else {
            printf("\nSorry, that's incorrect. You have %d attempts left.\n", --attempts);
            decimal = rand() % (1 << BITS);
        }
    }

    printf("\nGame over. The mystery decimal number was: %d\n", decimal);
    return 1;
}

void itob(int num[], char str[], int length) {
    int i = length;
    for (; i >= 0; i--) {
        str[i] = num[i] + '0';
        i--;
    }
    str[BITS] = '\0';
    int j = 0;
    for (i = 0; i < length; i++) {
        if (str[i] != '0') {
            j++;
        }
        if (j > 0) {
            str[i] = str[i] - '0' + '0' + 48;
        }
    }
}