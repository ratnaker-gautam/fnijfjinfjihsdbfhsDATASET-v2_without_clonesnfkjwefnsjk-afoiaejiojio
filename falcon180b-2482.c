//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1000

// Function to check if a string is a valid binary number
int is_binary(char* str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (str[i]!= '0' && str[i]!= '1') {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to convert a binary number to decimal
int binary_to_decimal(char* binary) {
    int decimal = 0;
    int power = 0;
    int length = strlen(binary);
    for (int i = length - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
    }
    return decimal;
}

// Function to convert a decimal number to binary
void decimal_to_binary(int decimal, char* binary) {
    int power = 0;
    while (decimal > 0) {
        int remainder = decimal % 2;
        binary[power] = remainder + '0';
        decimal /= 2;
        power++;
    }
    binary[power] = '\0';
    reverse(binary, power - 1);
}

// Function to reverse a string
void reverse(char* str, int length) {
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char binary[MAX_INPUT_LENGTH];
    int decimal = 0;
    printf("Enter a binary number: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    if (is_binary(input)) {
        decimal = binary_to_decimal(input);
        printf("Decimal: %d\n", decimal);
        decimal_to_binary(decimal, binary);
        printf("Binary: %s\n", binary);
    } else {
        printf("Invalid binary number!\n");
    }
    return 0;
}