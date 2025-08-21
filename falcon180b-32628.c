//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char *binary) {
    int i = 0;
    while (decimal > 0) {
        binary[i++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binary[i] = '\0';
    reverse_string(binary);
}

// Function to convert binary to decimal
int binary_to_decimal(char *binary) {
    int decimal = 0, i = 0;
    while (binary[i]!= '\0') {
        decimal += (binary[i] - '0') * pow(2, strlen(binary) - i - 1);
        i++;
    }
    return decimal;
}

// Function to reverse a string
void reverse_string(char *str) {
    int length = strlen(str);
    char *start = str;
    char *end = str + length - 1;
    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

// Function to check if a string is a valid binary number
int is_valid_binary(char *binary) {
    int i = 0;
    while (binary[i]!= '\0') {
        if (binary[i]!= '0' && binary[i]!= '1') {
            return 0;
        }
        i++;
    }
    return 1;
}

int main() {
    char decimal_input[MAX_INPUT_LENGTH];
    char binary_output[MAX_INPUT_LENGTH];

    printf("Enter a decimal number: ");
    scanf("%s", decimal_input);

    if (is_valid_binary(decimal_input)) {
        printf("Binary equivalent: ");
        decimal_to_binary(atoi(decimal_input), binary_output);
        printf("%s\n", binary_output);
    } else {
        printf("Invalid input. Please enter a valid decimal number.\n");
    }

    char binary_input[MAX_INPUT_LENGTH];
    int decimal_output;

    printf("Enter a binary number: ");
    scanf("%s", binary_input);

    if (is_valid_binary(binary_input)) {
        decimal_output = binary_to_decimal(binary_input);
        printf("Decimal equivalent: %d\n", decimal_output);
    } else {
        printf("Invalid input. Please enter a valid binary number.\n");
    }

    return 0;
}