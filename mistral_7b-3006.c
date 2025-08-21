//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 16

bool isHexDigit(char c) {
    return (isdigit(c) || (isalpha(c) && isupper(c) && c < 'Z' + 26) || (isalpha(c) && islower(c) && c < 'z' + 26));
}

void printDecimalEquivalent(unsigned long long hex) {
    char digits[64];
    int index = 0;
    do {
        digits[index++] = "0123456789ABCDEF"[hex % 16];
        hex /= 16;
    } while (hex > 0);

    for (int i = index - 1; i >= 0; i--)
        putchar(digits[i]);
    putchar('\n');
}

int main() {
    char input[MAX_INPUT_LENGTH + 3];
    unsigned long long hexValue;

    printf("Welcome to the Thoughtful Hexadecimal Converter!\n");
    printf("This program will convert a hexadecimal number to its decimal equivalent.\n\n");

    fgets(input, MAX_INPUT_LENGTH + 3, stdin);

    if (input[0] != '0' || input[1] != 'x') {
        printf("Invalid input. Please enter the hexadecimal number in the format '0xHHHHHH'.\n");
        return 1;
    }

    for (int i = 2, index = 0; i < MAX_INPUT_LENGTH + 2; i++) {
        if (!isHexDigit(input[i])) {
            printf("Invalid input. Hexadecimal digits only are allowed.\n");
            return 1;
        }

        hexValue += (isdigit(input[i]) ? (unsigned long long)input[i] - '0' : (unsigned long long)(input[i] - 'A' + 10) * 16U) << (4 * index++);
    }

    printf("\nThe decimal equivalent of the hexadecimal number '0x");
    for (int i = 0; i < MAX_INPUT_LENGTH + 2; i++)
        putchar(input[i]);
    printf("' is:\n");

    printDecimalEquivalent(hexValue);

    return 0;
}