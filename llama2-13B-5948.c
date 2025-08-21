//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_LEN 1024
#define MAX_OUTPUT_LEN 1024

void binary_to_decimal(char* binary, int* decimal);
void decimal_to_binary(int decimal, char* binary);

int main() {
    char binary[MAX_INPUT_LEN];
    int decimal;

    printf("Enter a binary number (max 1024 bits): ");
    fgets(binary, MAX_INPUT_LEN, stdin);

    binary_to_decimal(binary, &decimal);
    printf("The decimal equivalent of %s is %d.\n", binary, decimal);

    decimal_to_binary(decimal, binary);
    printf("The binary equivalent of %d is %s.\n", decimal, binary);

    return 0;
}

void binary_to_decimal(char* binary, int* decimal) {
    int i, j, count = 0;

    for (i = 0; binary[i] != '\0'; i++) {
        if (binary[i] == '1') {
            count++;
        }
    }

    *decimal = count;
}

void decimal_to_binary(int decimal, char* binary) {
    int i, j;

    for (i = 0; decimal != 0; i++) {
        j = decimal % 2;
        binary[i] = j + '0';
        decimal /= 2;
    }

    binary[i] = '\0';
}