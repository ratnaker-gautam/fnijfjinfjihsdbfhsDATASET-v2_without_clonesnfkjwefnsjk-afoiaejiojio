//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_SIZE 1024
#define MAX_BINARY_SIZE 1024

void binary_to_decimal(char *binary_str, int *decimal_result);
void decimal_to_binary(int decimal_value, char *binary_str);

int main() {
    char binary_str[MAX_INPUT_SIZE];
    int decimal_result = 0;

    printf("Enter a binary number (e.g. 101010): ");
    fgets(binary_str, MAX_INPUT_SIZE, stdin);

    binary_to_decimal(binary_str, &decimal_result);

    printf("The decimal value of %s is %d\n", binary_str, decimal_result);

    decimal_to_binary(decimal_result, binary_str);

    printf("The binary representation of %d is %s\n", decimal_result, binary_str);

    return 0;
}

void binary_to_decimal(char *binary_str, int *decimal_result) {
    int i, j, pow = 0;
    long long binary = 0;

    for (i = 0; i < strlen(binary_str); i++) {
        j = binary_str[i] - '0';
        if (j < 0) {
            j += 10;
        }
        binary += j * pow;
        pow *= 2;
    }

    *decimal_result = binary;
}

void decimal_to_binary(int decimal_value, char *binary_str) {
    int i, j, pow = 0;
    long long binary = 0;

    while (decimal_value != 0) {
        j = decimal_value % 2;
        binary = (binary << 1) + (j << 0);
        decimal_value /= 2;
        pow++;
    }

    for (i = pow - 1; i >= 0; i--) {
        binary_str[i] = binary % 2 ? '1' : '0';
        binary /= 2;
    }

    binary_str[0] = '1';
}