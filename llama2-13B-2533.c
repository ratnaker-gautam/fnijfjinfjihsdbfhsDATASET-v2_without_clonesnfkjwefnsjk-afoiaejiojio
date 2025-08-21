//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_BINARY_LENGTH 16

void binary_to_decimal(char binary[MAX_INPUT_LENGTH], int *decimal);
void decimal_to_binary(int decimal, char binary[MAX_INPUT_LENGTH]);

int main() {
    char binary[MAX_INPUT_LENGTH];
    int decimal;

    printf("Enter a binary number (max length %d): ", MAX_INPUT_LENGTH);
    fgets(binary, MAX_INPUT_LENGTH, stdin);

    binary_to_decimal(binary, &decimal);
    printf("The decimal equivalent of %s is %d.\n", binary, decimal);

    decimal_to_binary(decimal, binary);
    printf("The binary equivalent of %d is %s.\n", decimal, binary);

    return 0;
}

void binary_to_decimal(char binary[MAX_INPUT_LENGTH], int *decimal) {
    int i, j;
    long long int num = 0;

    for (i = 0; i < strlen(binary); i++) {
        if (binary[i] == '1') {
            num = num * 2 + 1;
        } else {
            num = num * 2;
        }
    }

    *decimal = num;
}

void decimal_to_binary(int decimal, char binary[MAX_INPUT_LENGTH]) {
    int i, j;
    long long int num = decimal;

    for (i = 0; i < log2(num); i++) {
        binary[i] = num % 2 == 0 ? '0' : '1';
        num /= 2;
    }

    while (num > 0) {
        binary[i] = num % 2 == 0 ? '0' : '1';
        num /= 2;
        i++;
    }

    binary[i] = '\0';
}