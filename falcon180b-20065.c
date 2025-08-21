//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SIZE 1000000

int main() {
    char input[MAX_SIZE];
    int i, j, len, digit, decimal, binary[MAX_SIZE];

    printf("Enter a decimal number: ");
    fgets(input, MAX_SIZE, stdin);
    len = strlen(input);

    // check for negative sign
    if (input[0] == '-') {
        for (i = 1; i < len; i++) {
            input[i] = input[i + 1];
        }
        len--;
    }

    // check for leading zeros
    while (len > 1 && input[0] == '0') {
        for (i = 0; i < len - 1; i++) {
            input[i] = input[i + 1];
        }
        len--;
    }

    // check for non-integer input
    for (i = 0; i < len; i++) {
        if (!isdigit(input[i])) {
            printf("Error: Invalid input!\n");
            return 0;
        }
    }

    // convert decimal to binary
    binary[0] = 0;
    for (i = len - 1; i >= 0; i--) {
        digit = input[i] - '0';
        decimal = 0;
        for (j = 0; j < 8; j++) {
            if (digit & (1 << j)) {
                decimal += pow(2, 7 - j);
            }
        }
        binary[i] = decimal;
    }

    // print binary result
    printf("Binary equivalent: ");
    for (i = 0; i < len; i++) {
        printf("%d", binary[i]);
    }
    printf("\n");

    return 0;
}