//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: funny
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// Function prototypes
int is_hex(char c);
void print_hex(unsigned int num);
int main() {
    char input[100];
    int i = 0;
    while (1) {
        // Get user input
        printf("Enter a hexadecimal number: ");
        fgets(input, 100, stdin);
        // Remove newline character
        input[strcspn(input, "\n")] = '\0';
        // Check if input is valid hexadecimal
        if (!is_hex(input[0])) {
            printf("Invalid input! Please enter a valid hexadecimal number.\n");
            continue;
        }
        // Convert hexadecimal to decimal
        int decimal = 0;
        for (int j = 0; j < strlen(input); j++) {
            if (is_hex(input[j])) {
                decimal = decimal * 16 + (input[j] - '0');
            } else {
                decimal = decimal * 16 + (input[j] - 'A' + 10);
            }
        }
        // Print result in hexadecimal and decimal
        printf("Hexadecimal: ");
        print_hex(decimal);
        printf("Decimal: %d\n", decimal);
        break;
    }
    return 0;
}

// Function to check if character is hexadecimal
int is_hex(char c) {
    if (isdigit(c)) {
        return 1;
    } else if (isalpha(c)) {
        if (c >= 'A' && c <= 'F') {
            return 1;
        } else if (c >= 'a' && c <= 'f') {
            return 1;
        }
    }
    return 0;
}

// Function to print hexadecimal number
void print_hex(unsigned int num) {
    char hex[10];
    int i = 0;
    while (num!= 0) {
        hex[i++] = (num % 16 < 10)? num % 16 + '0' : num % 16 + 'A' - 10;
        num /= 16;
    }
    for (int j = i - 1; j >= 0; j--) {
        printf("%c", hex[j]);
    }
}