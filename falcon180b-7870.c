//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LEN 100

// Function to check if a given string is a valid binary number
int is_binary(char *binary) {
    int len = strlen(binary);
    for (int i = 0; i < len; i++) {
        if (!isdigit(binary[i]) && binary[i]!= '0' && binary[i]!= '1') {
            return 0;
        }
    }
    return 1;
}

// Function to convert a binary number to decimal
int binary_to_decimal(char *binary) {
    int decimal = 0;
    int len = strlen(binary);
    for (int i = 0; i < len; i++) {
        if (binary[i] == '1') {
            decimal += pow(2, len - i - 1);
        }
    }
    return decimal;
}

// Function to convert a decimal number to binary
void decimal_to_binary(int decimal) {
    char binary[MAX_INPUT_LEN];
    int len = 0;
    while (decimal > 0) {
        binary[len++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binary[len] = '\0';
    printf("Binary: %s\n", binary);
}

int main() {
    char input[MAX_INPUT_LEN];
    printf("Enter a binary number: ");
    fgets(input, MAX_INPUT_LEN, stdin);
    input[strcspn(input, "\n")] = '\0';
    if (is_binary(input)) {
        int decimal = binary_to_decimal(input);
        printf("Decimal: %d\n", decimal);
        decimal_to_binary(decimal);
    } else {
        printf("Invalid binary number\n");
    }
    return 0;
}