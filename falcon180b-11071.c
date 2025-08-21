//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_DIGITS 32

char *binary_to_decimal(char *binary) {
    int decimal = 0, i = 0;
    while (binary[i]) {
        decimal *= 2;
        if (binary[i] == '1') {
            decimal += 1;
        }
        i++;
    }
    char *decimal_str = malloc(MAX_NUM_DIGITS * sizeof(char));
    sprintf(decimal_str, "%d", decimal);
    return decimal_str;
}

char *decimal_to_binary(int decimal) {
    char *binary = malloc(MAX_NUM_DIGITS * sizeof(char));
    int i = 0;
    while (decimal > 0) {
        binary[i] = (decimal % 2) + '0';
        decimal /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse(binary, i - 1);
    return binary;
}

void reverse(char *str, int len) {
    char *start = str;
    char *end = str + len - 1;
    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

int main() {
    char *binary_str = "101010";
    char *decimal_str = binary_to_decimal(binary_str);
    printf("Binary: %s\nDecimal: %s\n", binary_str, decimal_str);

    int decimal_int = 42;
    char *binary_int = decimal_to_binary(decimal_int);
    printf("Decimal: %d\nBinary: %s\n", decimal_int, binary_int);

    return 0;
}