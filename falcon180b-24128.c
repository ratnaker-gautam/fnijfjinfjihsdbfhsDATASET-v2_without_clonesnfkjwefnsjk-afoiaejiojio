//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

void convert_binary_to_decimal(char *binary, int *decimal);
void convert_decimal_to_binary(int decimal, char *binary);
void print_binary(char *binary);

int main() {
    char binary[MAX_LENGTH];
    int decimal;

    // Get binary input from user
    printf("Enter a binary number: ");
    fgets(binary, MAX_LENGTH, stdin);

    // Convert binary to decimal
    convert_binary_to_decimal(binary, &decimal);

    // Convert decimal to binary
    char binary_decimal[MAX_LENGTH];
    convert_decimal_to_binary(decimal, binary_decimal);

    // Print binary and decimal values
    printf("Binary: ");
    print_binary(binary);
    printf("Decimal: %d\n", decimal);
    printf("Binary (decimal representation): ");
    print_binary(binary_decimal);

    return 0;
}

void convert_binary_to_decimal(char *binary, int *decimal) {
    int power = 0;
    int bit = 0;
    int value = 0;
    int i = 0;

    // Reverse the binary string
    for (int j = strlen(binary) - 1; j >= 0; j--) {
        binary[j] = binary[i];
        i++;
    }

    // Convert binary to decimal
    while (binary[i]!= '\0') {
        bit = binary[i] - '0';
        value += bit * pow(2, power);
        power++;
        i++;
    }

    *decimal = value;
}

void convert_decimal_to_binary(int decimal, char *binary) {
    int power = 0;
    int bit = 0;
    int i = 0;

    // Convert decimal to binary
    while (decimal > 0) {
        bit = decimal % 2;
        binary[i] = bit + '0';
        i++;
        decimal /= 2;
    }

    // Reverse the binary string
    for (int j = i - 1; j >= 0; j--) {
        binary[j] = binary[i];
        i--;
    }

    binary[i] = '\0';
}

void print_binary(char *binary) {
    int i = 0;
    while (binary[i]!= '\0') {
        printf("%c", binary[i]);
        i++;
    }
}