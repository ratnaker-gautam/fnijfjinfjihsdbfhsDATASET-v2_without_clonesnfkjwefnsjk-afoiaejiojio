//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 64

// Function declarations
void stringToBinary(const char *str, char *binary);
void decimalToBinary(int n, char *binary);
void binaryToDecimal(const char *binary, int *decimal);
void displayNumericRepresentation(const char *binary);
void clearString(char *str, int size);

int main() {
    char input[MAX_LEN];
    char binary[MAX_LEN * 8 + 1]; // 8 bits per character + null terminator
    int decimalValue = 0;

    printf("=== Cryptic Binary Converter ===\n");
    printf("Enter a string (max %d characters): ", MAX_LEN - 1);
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character, if exists
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Step 1: Convert string to binary
    clearString(binary, sizeof(binary));
    stringToBinary(input, binary);
    printf("Binary representation: %s\n", binary);

    // Step 2: Convert binary to decimal
    binaryToDecimal(binary, &decimalValue);
    printf("Decimal value: %d\n", decimalValue);

    // Step 3: Display numeric representation
    displayNumericRepresentation(binary);

    return 0;
}

void stringToBinary(const char *str, char *binary) {
    while (*str) {
        decimalToBinary((unsigned char)*str, binary);
        str++;
        binary += 8; // Move the pointer 8 bits forward
    }
    *binary = '\0'; // Null terminate the binary string
}

void decimalToBinary(int n, char *binary) {
    for (int i = 7; i >= 0; i--) {
        binary[i] = (n & 1) ? '1' : '0';
        n >>= 1; // Right shift
    }
    binary[8] = '\0'; // Null terminate the binary array
}

void binaryToDecimal(const char *binary, int *decimal) {
    *decimal = 0;
    int len = strlen(binary);
    for (int i = 0; i < len; i++) {
        *decimal = (*decimal << 1) | (binary[i] - '0'); // Shift and add
    }
}

void displayNumericRepresentation(const char *binary) {
    printf("Numeric Representation of each byte:\n");
    for (int i = 0; i < strlen(binary); i += 8) {
        char byte[9]; // 8 bits + null terminator
        strncpy(byte, binary + i, 8);
        byte[8] = '\0'; // Null terminate byte
        int decimalValue;
        binaryToDecimal(byte, &decimalValue);
        printf("Byte %d: %s => %d\n", i/8 + 1, byte, decimalValue);
    }
}

void clearString(char *str, int size) {
    for (int i = 0; i < size; i++) {
        str[i] = '\0';
    }
}