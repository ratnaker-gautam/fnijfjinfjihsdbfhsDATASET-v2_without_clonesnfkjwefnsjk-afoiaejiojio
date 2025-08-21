//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 50

void die(const char *msg) {
    printf("\n%s\n", msg);
    exit(1);
}

unsigned int hex_to_decimal(char hex) {
    switch (hex) {
        case '0': return 0;
        case '1': return 1;
        case '2': return 2;
        case '3': return 3;
        case '4': return 4;
        case '5': return 5;
        case '6': return 6;
        case '7': return 7;
        case '8': return 8;
        case '9': return 9;
        case 'A':
        case 'a': return 10;
        case 'B':
        case 'b': return 11;
        case 'C':
        case 'c': return 12;
        case 'D':
        case 'd': return 13;
        case 'E':
        case 'e': return 14;
        case 'F':
        case 'f': return 15;
        default: die("Invalid hexadecimal digit.\n");
    }
}

unsigned int hex_string_to_decimal(char *hex_string) {
    unsigned int decimal = 0;
    int len = 0;

    while (hex_string[len] != '\0') {
        if (len >= MAX_INPUT_LENGTH) {
            die("Hex string too long.\n");
        }

        if (isdigit(hex_string[len]) || isalpha(hex_string[len])) {
            decimal = decimal * 16 + hex_to_decimal(hex_string[len]);
            len++;
        } else {
            die("Invalid character in hex string.\n");
        }
    }

    return decimal;
}

int main() {
    char hex_string[MAX_INPUT_LENGTH];

    printf("\nWelcome, survivor, to the Hex-Dec Converter v1.0.0\n");
    printf("Use it to convert hexadecimal numbers to decimal numbers.\n");
    printf("Enter the hex string (up to 50 characters long), or 'x' to exit.\n");

    while (1) {
        fgets(hex_string, MAX_INPUT_LENGTH, stdin);
        hex_string[strcspn(hex_string, "\n")] = '\0'; // remove newline character

        if (hex_string[0] == 'x' || hex_string[0] == 'X') {
            break;
        }

        unsigned int decimal = hex_string_to_decimal(hex_string);
        printf("\nThe decimal representation of '%s' is %u.\n", hex_string, decimal);

        printf("\nEnter the next hex string, or 'x' to exit.\n");
    }

    printf("\nGoodbye, survivor. May your journey be filled with salvage and discovery.\n");

    return 0;
}