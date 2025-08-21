//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_SIZE 1000

// Function prototypes
void convert(char *hex, char *decimal);
int is_hex(char c);

int main() {
    char hex[MAX_SIZE];
    char decimal[MAX_SIZE];

    printf("Enter a hexadecimal number: ");
    fgets(hex, MAX_SIZE, stdin);

    // Remove newline character from input
    hex[strcspn(hex, "\n")] = '\0';

    // Convert hexadecimal to decimal
    convert(hex, decimal);

    printf("Decimal equivalent: %s\n", decimal);

    return 0;
}

// Converts hexadecimal to decimal
void convert(char *hex, char *decimal) {
    int i = 0, j = 0;

    // Skip leading zeros
    while (isspace(hex[i])) {
        i++;
    }

    // Check if input is valid hexadecimal
    if (!is_hex(hex[i])) {
        strcpy(decimal, "Invalid input");
        return;
    }

    // Convert hexadecimal to decimal
    while (is_hex(hex[i])) {
        if (isupper(hex[i])) {
            decimal[j] = hex[i] - 'A' + 10;
        } else {
            decimal[j] = hex[i] - 'a' + 10;
        }
        i++;
        j++;
    }

    decimal[j] = '\0';
}

// Checks if a character is a hexadecimal digit
int is_hex(char c) {
    if (isdigit(c) ||
        (toupper(c) >= 'A' && toupper(c) <= 'F')) {
        return 1;
    }
    return 0;
}