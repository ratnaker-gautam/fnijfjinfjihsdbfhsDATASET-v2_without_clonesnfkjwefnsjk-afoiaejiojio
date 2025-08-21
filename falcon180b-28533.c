//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {
    char input[100];
    int decimal = 0, i = 0, j = 0, k = 0;
    char binary[100];
    int len;

    // Prompt user for input
    printf("Enter a decimal number: ");
    fgets(input, sizeof(input), stdin);

    // Convert input to uppercase
    for (i = 0; input[i]!= '\0'; i++) {
        if (isalpha(input[i])) {
            input[i] = toupper(input[i]);
        }
    }

    // Remove leading zeros
    while (input[i] == '0' && input[i]!= '\0') {
        i++;
    }

    // Convert decimal to binary
    while (input[i]!= '\0') {
        if (isdigit(input[i])) {
            decimal = decimal * 10 + input[i] - '0';
        } else {
            printf("Invalid input. Please enter a valid decimal number.\n");
            return 0;
        }
        i++;
    }

    // Convert binary to string
    binary[j] = '\0';
    while (decimal!= 0) {
        binary[k] = decimal % 2 + '0';
        k++;
        decimal /= 2;
    }
    for (j = k - 1; j >= 0; j--) {
        input[i] = binary[j];
        i++;
    }
    input[i] = '\0';

    // Print binary number
    printf("Binary equivalent: %s\n", input);

    return 0;
}