//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_INPUT_SIZE 1000
#define MAX_OUTPUT_SIZE (MAX_INPUT_SIZE * 10)

int main() {
    char input[MAX_INPUT_SIZE] = {0};
    char output[MAX_OUTPUT_SIZE] = {0};
    int input_size = 0;
    int output_size = 0;

    // Get user input
    printf("Enter a binary number: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input_size = strlen(input);

    // Check if input is valid binary
    for (int i = 0; i < input_size; i++) {
        if (!isdigit(input[i]) && input[i]!= '0' && input[i]!= '1') {
            printf("Invalid binary input.\n");
            return 1;
        }
    }

    // Convert binary to decimal
    int decimal = 0;
    int power = 0;
    for (int i = input_size - 1; i >= 0; i--) {
        if (input[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
    }

    // Convert decimal to binary
    char binary[MAX_OUTPUT_SIZE] = {0};
    int binary_index = 0;
    while (decimal > 0) {
        int remainder = decimal % 10;
        binary[binary_index++] = remainder + '0';
        decimal /= 10;
    }

    // Reverse binary string
    for (int i = 0; i < binary_index / 2; i++) {
        char temp = binary[i];
        binary[i] = binary[binary_index - i - 1];
        binary[binary_index - i - 1] = temp;
    }

    // Pad binary string with leading zeros
    while (binary_index < MAX_OUTPUT_SIZE) {
        binary[binary_index++] = '0';
    }

    // Print results
    printf("Binary: %s\n", input);
    printf("Decimal: %d\n", decimal);
    printf("Binary: %s\n", binary);

    return 0;
}