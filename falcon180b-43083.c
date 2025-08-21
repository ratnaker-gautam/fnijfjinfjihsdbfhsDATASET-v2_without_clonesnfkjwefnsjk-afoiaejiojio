//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1000

// Function to convert binary to decimal
int binary_to_decimal(char *binary_str) {
    int decimal = 0;
    int i = 0;
    int power = 1;
    while (binary_str[i]!= '\0') {
        if (binary_str[i] == '1') {
            decimal += power;
        }
        power *= 2;
        i++;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char *binary_str) {
    int i = 0;
    while (decimal > 0) {
        if (decimal % 2 == 1) {
            binary_str[i] = '1';
        } else {
            binary_str[i] = '0';
        }
        decimal /= 2;
        i++;
    }
    binary_str[i] = '\0';
    reverse_string(binary_str);
}

// Function to reverse a string
void reverse_string(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main() {
    char binary_str[MAX_INPUT_LENGTH];
    char decimal_str[MAX_INPUT_LENGTH];

    // Get user input
    printf("Enter a binary number: ");
    scanf("%s", binary_str);

    // Convert binary to decimal
    int decimal = binary_to_decimal(binary_str);

    // Convert decimal to binary
    decimal_to_binary(decimal, decimal_str);

    // Print results
    printf("Binary: %s\n", binary_str);
    printf("Decimal: %d\n", decimal);
    printf("Decimal to Binary: %s\n", decimal_str);

    return 0;
}