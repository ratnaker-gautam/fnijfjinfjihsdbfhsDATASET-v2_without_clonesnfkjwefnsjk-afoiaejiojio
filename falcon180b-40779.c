//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_LENGTH 32

typedef struct {
    char binary[MAX_NUM_LENGTH];
    int decimal;
} number_t;

void convert_decimal_to_binary(number_t *num) {
    char *binary = num->binary;
    int decimal = num->decimal;
    int i = 0;

    while (decimal > 0) {
        binary[i++] = decimal % 2 + '0';
        decimal /= 2;
    }

    binary[i] = '\0';
}

void convert_binary_to_decimal(number_t *num) {
    char *binary = num->binary;
    int decimal = 0;
    int i = 0;

    while (binary[i]!= '\0') {
        decimal *= 2;
        decimal += binary[i] - '0';
        i++;
    }

    num->decimal = decimal;
}

int main() {
    number_t num;
    char input[MAX_NUM_LENGTH];

    while (1) {
        printf("Enter a decimal number: ");
        fgets(input, MAX_NUM_LENGTH, stdin);
        if (strlen(input) == 0) {
            continue;
        }

        num.decimal = atoi(input);
        strcpy(num.binary, "");

        convert_decimal_to_binary(&num);
        printf("Binary: %s\n", num.binary);

        convert_binary_to_decimal(&num);
        printf("Decimal: %d\n", num.decimal);
    }

    return 0;
}