//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int decimal;
    char binary[33];
} Conversion;

void it_cant_be_binary(char str[], int *size) {
    *size = 0;
    printf("Oh, NO! It's not binary at all!\n");
    printf("Size is set to zero, and we're exiting this function!\n");
    exit(1);
}

int binary_to_decimal(char binary[]) {
    int decimal = 0, power = 0;

    for (int i = strlen(binary) - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal += (1 << power);
        }
        power++;
    }

    return decimal;
}

void binary_input(char str[], int *size) {
    char c;
    int counter = 0;

    printf("Enter binary number: ");
    fgets(str, sizeof(str), stdin);

    for (int i = 0; i < strlen(str); i++) {
        if (isspace(str[i])) {
            str[i] = '\0';
            break;
        }

        if (str[i] != '0' && str[i] != '1') {
            it_cant_be_binary(str, size);
        }

        if (str[i] == '1') {
            str[counter++] = '1';
        }

        if (str[i] == '0') {
            str[counter++] = '0';
        }
    }

    str[counter] = '\0';
    *size = counter;
}

int main() {
    char binary_str[33];
    int size;

    binary_input(binary_str, &size);

    if (size == 0) {
        printf("You didn't enter a binary number! Exiting...\n");
        return 1;
    }

    Conversion conversion;

    conversion.decimal = binary_to_decimal(binary_str);

    printf("The decimal representation of the binary number %s is %d.\n", binary_str, conversion.decimal);

    return 0;
}