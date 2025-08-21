//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

void binary_to_decimal(char *binary, int *decimal) {
    int i, j;
    int power = 0;
    int len = strlen(binary);
    int digit = 0;

    *decimal = 0;

    for (i = len - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            digit = 1;
        } else {
            digit = 0;
        }

        *decimal += digit * pow(2, power);
        power++;
    }
}

void decimal_to_binary(int decimal, char *binary) {
    int i, j;
    int power = 0;
    int len = 0;
    char c;

    binary[0] = '0';
    binary[1] = 'b';
    len = 2;

    while (decimal > 0) {
        c = decimal % 2;
        binary[len] = c + '0';
        len++;
        decimal /= 2;
    }

    binary[len] = '\0';
    for (i = 0, j = len - 1; i < j; i++, j--) {
        c = binary[i];
        binary[i] = binary[j];
        binary[j] = c;
    }
}

int main() {
    char binary[BUF_SIZE];
    int decimal;
    int len;

    printf("Enter a binary number: ");
    fgets(binary, BUF_SIZE, stdin);

    len = strlen(binary);

    if (len == 0) {
        printf("Error: Empty input\n");
        return 1;
    }

    if (binary[0]!= '0' || binary[1]!= 'b') {
        printf("Error: Invalid input\n");
        return 1;
    }

    binary_to_decimal(binary + 2, &decimal);

    printf("Decimal: %d\n", decimal);

    decimal_to_binary(decimal, binary + 2);

    printf("Binary: %s\n", binary);

    return 0;
}