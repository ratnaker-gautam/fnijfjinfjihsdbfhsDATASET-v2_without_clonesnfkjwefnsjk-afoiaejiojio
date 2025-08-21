//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int main(int argc, char **argv) {
    char input[100];
    int i = 0, j = 0;
    int len = 0;
    char output[100];
    char hex[100];

    // Prompt user for input
    printf("Enter a hexadecimal number: ");

    // Read input
    fgets(input, 100, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (i = 0; input[i]!= '\0'; i++) {
        if (isalpha(input[i])) {
            input[i] = toupper(input[i]);
        }
    }

    // Check if input is a valid hexadecimal number
    if (strspn(input, "0123456789ABCDEF")!= strlen(input)) {
        printf("Invalid hexadecimal number.\n");
        return 1;
    }

    // Convert hexadecimal number to decimal
    for (i = 0; input[i]!= '\0'; i++) {
        if (isdigit(input[i])) {
            hex[j] = input[i];
            j++;
        } else if (isalpha(input[i])) {
            if (isupper(input[i])) {
                hex[j] = input[i] - 55;
            } else {
                hex[j] = input[i] - 48;
            }
            j++;
        }
    }

    // Convert decimal number to binary
    while (hex[len]!= '\0') {
        sprintf(&output[i], "%d", hex[len]);
        i++;
        len++;
    }

    // Print output
    printf("Decimal: %s\n", output);

    return 0;
}