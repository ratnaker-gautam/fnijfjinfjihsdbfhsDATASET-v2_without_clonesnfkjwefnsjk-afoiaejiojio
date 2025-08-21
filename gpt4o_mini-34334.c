//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototype declarations
void printBinary(int n);
void convertDecimalToBinary(int decimal);
char* reverseString(char* str);
void futuristicBinaryDisplay(int decimal);
void handleUserInput();

int main() {
    printf("========================================\n");
    printf("     Welcome to the Futuristic Binary    \n");
    printf("           Converter 2099                \n");
    printf("========================================\n");

    handleUserInput();

    return 0;
}

void handleUserInput() {
    char input[100];
    int decimal;

    while (1) {
        printf("Enter a decimal number (type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';  // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye, intergalactic traveler!\n");
            break;
        }

        decimal = atoi(input);
        
        if (decimal < 0) {
            printf("Error: only non-negative integers are allowed.\n");
            continue;
        }

        futuristicBinaryDisplay(decimal);
    }
}

void futuristicBinaryDisplay(int decimal) {
    printf("Converting %d into binary...\n", decimal);
    printf("Futuristic Binary Representation: ");
    
    convertDecimalToBinary(decimal);
    printf("\n========================================\n");
}

void convertDecimalToBinary(int decimal) {
    char binary[64];
    int index = 0;

    if (decimal == 0) {
        printf("0");
        return;
    }

    while (decimal > 0) {
        binary[index++] = (decimal % 2) + '0';
        decimal = decimal / 2;
    }

    binary[index] = '\0';
    reverseString(binary);
    
    printf("%s", binary);
}

char* reverseString(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
    return str;
}