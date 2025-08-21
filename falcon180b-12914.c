//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_HEX_LENGTH 1000

int isValidHex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}

int hexToDec(char hex) {
    if (hex >= 'A' && hex <= 'F') {
        return hex - 'A' + 10;
    } else if (hex >= 'a' && hex <= 'f') {
        return hex - 'a' + 10;
    } else if (hex >= '0' && hex <= '9') {
        return hex - '0';
    }
    return -1;
}

int decToHex(int dec) {
    if (dec < 10) {
        return dec + '0';
    } else if (dec < 16) {
        return dec + 'A' - 10;
    }
    return -1;
}

int main() {
    char hexStr[MAX_HEX_LENGTH];
    int hexLen = 0;
    int decLen = 0;
    char decStr[MAX_HEX_LENGTH];
    
    // Get hex input from user
    printf("Enter a hexadecimal number: ");
    fgets(hexStr, MAX_HEX_LENGTH, stdin);
    hexLen = strlen(hexStr);
    
    // Validate hex input
    for (int i = 0; i < hexLen; i++) {
        if (!isValidHex(hexStr[i])) {
            printf("Invalid hexadecimal input.\n");
            return 1;
        }
    }
    
    // Convert hex to decimal
    for (int i = 0; i < hexLen; i++) {
        int hexDigit = hexToDec(hexStr[i]);
        if (hexDigit == -1) {
            printf("Invalid hexadecimal input.\n");
            return 1;
        }
        decStr[decLen++] = hexDigit + '0';
    }
    
    // Print result
    printf("Decimal equivalent: %s\n", decStr);
    
    return 0;
}