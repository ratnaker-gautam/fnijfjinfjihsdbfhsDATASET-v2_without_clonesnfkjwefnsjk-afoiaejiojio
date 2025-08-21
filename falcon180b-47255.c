//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000

typedef struct {
    char *binary;
    int decimal;
} BinaryDecimal;

int main() {
    char input[MAX_SIZE];
    BinaryDecimal result;
    int i, j, length, sign;

    printf("Enter a binary number: ");
    fgets(input, MAX_SIZE, stdin);
    length = strlen(input);

    // Check for leading zeros
    for (i = 0; i < length; i++) {
        if (input[i] == '0' && i > 0) {
            printf("Error: Leading zeros not allowed.\n");
            return 1;
        }
    }

    // Check for negative sign
    if (input[0] == '-') {
        sign = -1;
        input[0] = '\0';
        length--;
    } else {
        sign = 1;
    }

    // Convert binary to decimal
    result.binary = input;
    result.decimal = 0;
    for (i = length - 1, j = 0; i >= 0; i--, j++) {
        result.decimal += (input[i] - '0') * pow(2, j);
    }

    // Print result
    if (sign == -1) {
        printf("-");
    }
    printf("%d\n", result.decimal);

    return 0;
}