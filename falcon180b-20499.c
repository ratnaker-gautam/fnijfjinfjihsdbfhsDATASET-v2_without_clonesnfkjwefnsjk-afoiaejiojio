//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

void binaryToDecimal(char *binary, int *decimal) {
    int i, j, k = 0, base = 1;
    char temp[MAX_SIZE];

    strcpy(temp, binary);
    for (i = strlen(temp) - 1, j = 0; i >= 0; i--, j++) {
        if (temp[i] == '1') {
            *decimal += base;
        }
        base *= 2;
    }
}

void decimalToBinary(int decimal, char *binary) {
    int i, remainder;

    for (i = 0; decimal > 0; i++) {
        remainder = decimal % 2;
        decimal /= 2;
        binary[i] = remainder + '0';
    }
    binary[i] = '\0';
    reverse(binary);
}

void reverse(char *str) {
    int i, j, len = strlen(str);

    for (i = 0, j = len - 1; i < j; i++, j--) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char binary[MAX_SIZE], decimal[MAX_SIZE];
    int choice, decimalValue = 0;

    printf("Enter a binary number (up to 1000 digits): ");
    scanf("%s", binary);

    binaryToDecimal(binary, &decimalValue);

    printf("Decimal equivalent: %d\n", decimalValue);

    printf("Do you want to convert the decimal number back to binary? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        decimalToBinary(decimalValue, decimal);
        printf("Binary equivalent: %s\n", decimal);
    }

    return 0;
}