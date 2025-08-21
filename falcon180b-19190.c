//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_INPUT_SIZE 100
#define MAX_BINARY_SIZE 1000

int main() {
    char input[MAX_INPUT_SIZE];
    char binary[MAX_BINARY_SIZE];
    int i, j, input_size, binary_size;
    int is_valid = 1;

    printf("Enter a decimal number (up to %d digits): ", MAX_INPUT_SIZE - 1);
    fgets(input, MAX_INPUT_SIZE, stdin);
    input_size = strlen(input);

    // Remove leading/trailing whitespace
    for (i = 0; i < input_size; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            input_size--;
        }
    }

    // Check for non-numeric characters
    for (i = 0; i < input_size; i++) {
        if (!isdigit(input[i])) {
            printf("Invalid input: %s is not a valid decimal number.\n", input);
            is_valid = 0;
            break;
        }
    }

    if (!is_valid) {
        return 1;
    }

    // Convert decimal to binary
    binary_size = 0;
    for (i = 0; i < input_size; i++) {
        int digit = input[i] - '0';
        int j = 0;
        while (digit > 0) {
            binary[binary_size++] = (digit & 1) + '0';
            digit >>= 1;
        }
        while (j < 8 - input_size) {
            binary[binary_size++] = '0';
            j++;
        }
    }
    binary[binary_size] = '\0';

    printf("Binary representation: %s\n", binary);

    return 0;
}