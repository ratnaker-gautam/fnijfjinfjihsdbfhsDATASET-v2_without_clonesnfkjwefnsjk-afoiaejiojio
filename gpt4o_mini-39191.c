//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

void decimalToHex(int decimal);
void binaryToHex(const char *binary);
int isBinary(const char *binary);
void printHexChar(char c);
void printHexString(const char *hex);

int main() {
    char input[BUFFER_SIZE];
    int choice;

    printf("Hexadecimal Converter\n");
    printf("Choose an option:\n");
    printf("1. Convert Decimal to Hexadecimal\n");
    printf("2. Convert Binary to Hexadecimal\n");
    printf("Enter your choice (1 or 2): ");
    
    fgets(input, BUFFER_SIZE, stdin);
    choice = atoi(input);

    switch(choice) {
        case 1:
            printf("Enter a decimal number: ");
            fgets(input, BUFFER_SIZE, stdin);
            int decimal = atoi(input);
            decimalToHex(decimal);
            break;
        case 2:
            printf("Enter a binary number: ");
            fgets(input, BUFFER_SIZE, stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline character
            if(isBinary(input)) {
                binaryToHex(input);
            } else {
                printf("Invalid binary number.\n");
            }
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }
    
    return 0;
}

void decimalToHex(int decimal) {
    char hex[100];
    int count = 0;

    if (decimal == 0) {
        printf("Hexadecimal: 0\n");
        return;
    }

    while (decimal > 0) {
        int remainder = decimal % 16;
        hex[count++] = (remainder < 10) ? (remainder + '0') : (remainder - 10 + 'A');
        decimal /= 16;
    }

    printf("Hexadecimal: ");
    for (int i = count - 1; i >= 0; i--) {
        putchar(hex[i]);
    }
    printf("\n");
}

void binaryToHex(const char *binary) {
    int decimal = 0;
    int base = 1;
    int len = strlen(binary);

    for (int i = len - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal += base;
        }
        base *= 2;
    }

    decimalToHex(decimal);
}

int isBinary(const char *binary) {
    for (int i = 0; binary[i] != '\0'; i++) {
        if (binary[i] != '0' && binary[i] != '1') {
            return 0; // Not a valid binary
        }
    }
    return 1; // Valid binary
}

void printHexChar(char c) {
    printf("%02X ", (unsigned char)c);
}

void printHexString(const char *hex) {
    printf("Hexadecimal string: ");
    while (*hex) {
        printHexChar(*hex++);
    }
    printf("\n");
}