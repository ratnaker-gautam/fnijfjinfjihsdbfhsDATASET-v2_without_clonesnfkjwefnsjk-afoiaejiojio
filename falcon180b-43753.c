//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_STRING_LENGTH 16

int main() {
    char input[MAX_LINE_LENGTH];
    char hex[MAX_LINE_LENGTH];
    char output[MAX_LINE_LENGTH];
    int i, j, length;

    // Prompt for user input
    printf("Enter a hexadecimal number: ");

    // Read input from user
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (i = 0; i < strlen(input); i++) {
        input[i] = toupper(input[i]);
    }

    // Convert hexadecimal to binary
    for (i = 0, j = strlen(input) - 1; i < strlen(input); i++, j--) {
        if (isxdigit(input[i])) {
            if (isdigit(input[i])) {
                hex[j] = input[i] - '0';
            } else {
                hex[j] = input[i] - 'A' + 10;
            }
        } else {
            printf("Invalid hexadecimal number.\n");
            return 1;
        }
    }

    // Convert binary to decimal
    length = strlen(hex) - 1;
    for (i = 0, j = 0; i < length; i++) {
        if (isdigit(hex[i])) {
            output[j] = hex[i];
            j++;
        } else {
            printf("Invalid hexadecimal number.\n");
            return 1;
        }
    }
    output[j] = '\0';

    // Display decimal equivalent
    printf("Decimal equivalent: %s\n", output);

    return 0;
}