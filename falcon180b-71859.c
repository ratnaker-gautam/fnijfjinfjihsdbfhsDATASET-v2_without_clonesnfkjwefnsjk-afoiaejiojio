//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

// Function to convert binary to decimal
int binaryToDecimal(char* binary) {
    int decimal = 0;
    int power = 0;
    
    for (int i = strlen(binary) - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
    }
    
    return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char* binary) {
    int power = 0;
    
    while (decimal > 0) {
        if (decimal % 2 == 1) {
            strcat(binary, "1");
        } else {
            strcat(binary, "0");
        }
        decimal /= 2;
        power++;
    }
    
    // Reverse the binary string
    for (int i = 0; i < strlen(binary) / 2; i++) {
        char temp = binary[i];
        binary[i] = binary[strlen(binary) - i - 1];
        binary[strlen(binary) - i - 1] = temp;
    }
}

int main() {
    char input[MAX_LINE_LENGTH];
    char binary[MAX_LINE_LENGTH];
    int decimal;
    
    // Prompt user for input
    printf("Enter a binary number: ");
    fgets(input, MAX_LINE_LENGTH, stdin);
    
    // Convert binary to decimal
    decimal = binaryToDecimal(input);
    
    // Convert decimal to binary
    decimalToBinary(decimal, binary);
    
    // Print the results
    printf("Binary: %s\nDecimal: %d\n", input, decimal);
    
    return 0;
}