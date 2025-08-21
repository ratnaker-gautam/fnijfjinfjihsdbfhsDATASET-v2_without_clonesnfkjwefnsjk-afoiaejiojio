//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEX_LENGTH 32
#define HEX_CHARS "0123456789abcdef"

// Function to convert a hexadecimal string to an integer
int hex_to_int(char* hex) {
    int value = 0;
    int i = 0;
    while (hex[i]!= '\0') {
        char c = hex[i];
        if (c >= '0' && c <= '9') {
            value = value * 16 + (c - '0');
        } else if (c >= 'A' && c <= 'F') {
            value = value * 16 + (c - 'A' + 10);
        } else if (c >= 'a' && c <= 'f') {
            value = value * 16 + (c - 'a' + 10);
        } else {
            printf("Invalid hexadecimal character: %c\n", c);
            exit(1);
        }
        i++;
    }
    return value;
}

// Function to convert an integer to a hexadecimal string
void int_to_hex(int value, char* hex) {
    int i = 0;
    while (value > 0) {
        int digit = value % 16;
        if (digit < 10) {
            hex[i] = digit + '0';
        } else {
            hex[i] = digit + 'A' - 10;
        }
        i++;
        value /= 16;
    }
    hex[i] = '\0';
    reverse(hex, i);
}

// Function to reverse a string
void reverse(char* str, int length) {
    char temp;
    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char hex[MAX_HEX_LENGTH];
    char input[MAX_HEX_LENGTH];
    int value;

    // Prompt user for input
    printf("Enter a hexadecimal string: ");
    fgets(input, MAX_HEX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (int i = 0; input[i]!= '\0'; i++) {
        input[i] = toupper(input[i]);
    }

    // Convert input to integer
    value = hex_to_int(input);

    // Convert integer to hexadecimal string
    int_to_hex(value, hex);

    // Print result
    printf("Hexadecimal: %s\n", hex);

    return 0;
}