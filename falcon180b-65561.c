//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_LENGTH 32

int main(int argc, char *argv[]) {
    char input_str[MAX_NUM_LENGTH + 1];
    char *endptr;
    long int decimal;
    int binary_length;
    char binary_str[MAX_NUM_LENGTH + 1];

    printf("Enter a decimal number: ");
    fgets(input_str, MAX_NUM_LENGTH + 1, stdin);

    // Remove newline character from input string
    input_str[strcspn(input_str, "\n")] = '\0';

    // Convert input string to decimal
    decimal = strtol(input_str, &endptr, 10);

    if (endptr == input_str || *endptr!= '\0') {
        printf("Invalid input\n");
        return 1;
    }

    // Convert decimal to binary
    binary_str[MAX_NUM_LENGTH - 1] = '\0';
    binary_length = 0;
    while (decimal > 0) {
        binary_str[binary_length++] = (decimal % 2) + '0';
        decimal /= 2;
    }

    // Reverse binary string
    for (int i = 0; i < binary_length / 2; i++) {
        char temp = binary_str[i];
        binary_str[i] = binary_str[binary_length - i - 1];
        binary_str[binary_length - i - 1] = temp;
    }

    // Pad binary string with leading zeros
    for (int i = binary_length; i < MAX_NUM_LENGTH; i++) {
        binary_str[i] = '0';
    }

    printf("Binary representation: %s\n", binary_str);

    return 0;
}