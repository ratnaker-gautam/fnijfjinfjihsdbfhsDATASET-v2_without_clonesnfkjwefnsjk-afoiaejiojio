//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

// Function to reverse a string
void reverse_string(char* str, int length) {
    char temp;
    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to convert binary to decimal
int binary_to_decimal(char* binary_str) {
    int decimal_value = 0;
    int power = 0;
    int length = strlen(binary_str);

    // Iterate over the binary string in reverse order
    for (int i = length - 1; i >= 0; i--) {
        char current_char = binary_str[i];

        // Check if the current character is a 1 or 0
        if (current_char == '1') {
            // If it's a 1, add the appropriate power of 2 to the decimal value
            decimal_value += pow(2, power);
        }

        power++;
    }

    return decimal_value;
}

// Function to convert decimal to binary
void decimal_to_binary(int decimal_value) {
    char binary_str[33];
    int quotient = decimal_value;
    int remainder;

    // Iterate until the quotient is 0
    while (quotient > 0) {
        remainder = quotient % 2;
        strcat(binary_str, remainder == 0? "0" : "1");
        quotient /= 2;
    }

    // Reverse the binary string
    reverse_string(binary_str, strlen(binary_str));

    // Print the binary string
    printf("%s\n", binary_str);
}

// Main function
int main() {
    char input_str[MAX_LINE_LENGTH];

    // Prompt the user to enter a number
    printf("Enter a number: ");
    fgets(input_str, MAX_LINE_LENGTH, stdin);

    // Convert the input string to an integer
    int input_value = atoi(input_str);

    // Convert the integer to binary
    decimal_to_binary(input_value);

    return 0;
}