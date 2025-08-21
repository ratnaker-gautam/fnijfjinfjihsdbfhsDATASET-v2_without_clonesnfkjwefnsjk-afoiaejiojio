//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    int i, j;
    int decimal;
    int binary[MAX_LENGTH];
    int binary_len;
    int is_valid_input = 1;

    printf("Welcome to the C Binary Converter!\n");
    printf("Please enter a decimal number: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Check if input is valid
    for (i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            is_valid_input = 0;
            break;
        }
    }

    if (!is_valid_input) {
        printf("Invalid input. Please enter a valid decimal number.\n");
        return 1;
    }

    // Convert decimal to binary
    decimal = atoi(input);
    binary_len = 0;
    while (decimal > 0) {
        binary[binary_len++] = decimal % 2;
        decimal /= 2;
    }

    // Reverse binary array
    for (i = 0; i < binary_len / 2; i++) {
        int temp = binary[i];
        binary[i] = binary[binary_len - i - 1];
        binary[binary_len - i - 1] = temp;
    }

    // Add leading zeros
    for (i = binary_len; i < MAX_LENGTH; i++) {
        binary[i] = 0;
    }

    // Convert binary to uppercase
    for (i = 0; i < MAX_LENGTH; i++) {
        if (binary[i] == 1) {
            output[i] = '1';
        } else {
            output[i] = '0';
        }
    }

    printf("Decimal number: %s\n", input);
    printf("Binary number: %s\n", output);

    return 0;
}