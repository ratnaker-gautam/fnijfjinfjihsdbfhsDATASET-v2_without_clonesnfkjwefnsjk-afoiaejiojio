//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

void decToBinary(int n, char *binary) {
    int index = 0;
    while (n > 0) {
        binary[index++] = (n % 2) + '0'; // Convert to char
        n /= 2; // Divide by 2
    }
    binary[index] = '\0'; // Null terminate the binary string
    
    // Reverse string
    for (int i = 0; i < index / 2; i++) {
        char temp = binary[i];
        binary[i] = binary[index - i - 1];
        binary[index - i - 1] = temp;
    }
}

void binaryToDec(const char *binary) {
    int decimal = 0;
    while (*binary) {
        decimal = (decimal << 1) | (*binary - '0'); // Shift left and add the bit
        binary++;
    }
    printf("Decimal equivalent: %d\n", decimal);
}

void invalidInput() {
    printf("Guess what? That's not a number!\n");
    printf("Please try again with a valid non-negative integer!\n");
}

int main() {
    printf("Welcome to the Ultimate Binary Converter!\n");
    
    char choice;
    do {
        printf("\nEnter a non-negative decimal integer to convert to binary: ");
        char input[20];
        if (fgets(input, sizeof(input), stdin) != NULL) {
            int number;
            char *endptr;

            // Convert input to an integer
            number = strtol(input, &endptr, 10);
            
            // Check for invalid input
            if (*endptr != '\n' && *endptr != '\0') {
                invalidInput();
                continue;
            }

            // Check for negative input
            if (number < 0) {
                invalidInput();
                continue;
            }

            char binary[65]; // Enough for 64-bit binary plus null terminator
            decToBinary(number, binary);
            printf("Binary equivalent: %s\n", binary);
        }

        printf("Do you want to convert another number? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // Clear the input buffer
    } while (choice == 'y' || choice == 'Y');

    printf("Thanks for playing the Binary Conversion Game!\n");
    return 0;
}