//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 64

void hexToDecimal(char *hex, int *decimal) {
    *decimal = 0;
    for (int i = 0; hex[i] != '\0'; i++) {
        int nibble = hex[i];
        if (isdigit(nibble))
            *decimal += (nibble - '0') << (4 * (3 - (i % 3)));
        else if (isalpha(nibble))
            *decimal += (nibble - 'A' + 10) << (4 * (3 - (i % 3)));
    }
}

void decimalToHex(int decimal, char *hex) {
    int digits[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    int index;

    *hex = '\0';
    while (decimal != 0) {
        index = decimal % 16;
        *hex++ = digits[index];
        decimal /= 16;
    }
    *hex = '\0';
    reverseString(hex - 1, hex);
}

void reverseString(char *start, char *end) {
    char temp;

    while (start < end) {
        temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

int main(int argc, char *argv[]) {
    char input[MAX_INPUT_SIZE];
    char output[MAX_INPUT_SIZE];
    int decimal;

    if (argc != 3) {
        printf("Usage: %s <hexadecimal string> <decimal>\n", argv[0]);
        return 1;
    }

    strncpy(input, argv[1], MAX_INPUT_SIZE);
    hexToDecimal(input, &decimal);

    decimalToHex(decimal, output);
    printf("Decimal: %d\n", decimal);
    printf("Hexadecimal: %s\n", output);

    return 0;
}