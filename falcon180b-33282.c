//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int main() {
    char input[MAX_LENGTH];
    char hexOutput[MAX_LENGTH];
    int i = 0;
    int j = 0;
    int length = 0;
    int isHex = 0;

    // Prompt user for input
    printf("Enter a string to convert to hexadecimal: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is valid hexadecimal
    for (i = 0; i < strlen(input); i++) {
        if (!isxdigit(input[i])) {
            printf("Error: Invalid input. Please enter a valid hexadecimal string.\n");
            return 1;
        }
    }

    // Convert input to uppercase
    for (i = 0; i < strlen(input); i++) {
        if (isxdigit(input[i])) {
            input[i] = toupper(input[i]);
        }
    }

    // Convert input to hexadecimal
    for (i = 0; i < strlen(input); i++) {
        if (isxdigit(input[i])) {
            sprintf(&hexOutput[j], "%02X", (int)input[i]);
            j += 2;
        }
    }

    // Print output
    printf("Hexadecimal: %s\n", hexOutput);

    return 0;
}