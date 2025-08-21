//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    int i, j;

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Validate input
    for (i = 0; i < strlen(input); i++) {
        if (!isxdigit(input[i])) {
            printf("Invalid input. Please enter a valid hexadecimal number.\n");
            exit(1);
        }
    }

    // Convert hexadecimal to decimal
    for (i = 0, j = 0; i < strlen(input); i++) {
        if (isdigit(input[i])) {
            output[j++] = input[i];
        } else {
            output[j++] = input[i] - 'A' + 10;
        }
    }

    // Reverse the decimal number
    for (i = 0, j = strlen(output) - 1; i < j; i++, j--) {
        char temp = output[i];
        output[i] = output[j];
        output[j] = temp;
    }

    // Add leading zeros if necessary
    while (strlen(output) < 8) {
        output[strlen(output)] = '0';
    }

    // Print the decimal number
    printf("Decimal equivalent: %s\n", output);

    return 0;
}