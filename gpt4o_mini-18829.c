//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

void printHexadecimal(int number) {
    if (number < 0) {
        number = -number; // Handle negative numbers
        printf("Hexadecimal Representation (negated): -0x");
    } else {
        printf("Hexadecimal Representation: 0x");
    }

    // Buffer to store hexadecimal digits
    char hexBuffer[20];
    int index = 0;

    do {
        int remainder = number % 16;
        // Convert remainder to corresponding hex character
        if (remainder < 10) {
            hexBuffer[index++] = '0' + remainder; // '0' to '9'
        } else {
            hexBuffer[index++] = 'A' + (remainder - 10); // 'A' to 'F'
        }
        number /= 16; // Reduce the number
    } while (number != 0);

    // Print the characters in reverse order since the last digit comes first
    for (int i = index - 1; i >= 0; i--) {
        putchar(hexBuffer[i]);
    }
    putchar('\n');
}

int main() {
    char input[100]; // To store user's input
    int number;
    char* endptr;
    int validInput;

    while (1) {
        printf("Enter an integer to convert to hexadecimal (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin); // Read user input
        
        // Check for exit condition
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Convert string input to integer
        number = strtol(input, &endptr, 10);
        
        // Validate the conversion
        validInput = (endptr != input) && (*endptr == '\n' || *endptr == '\0');
        if (validInput) {
            printHexadecimal(number);
        } else {
            printf("Invalid input! Please enter a valid integer.\n");
        }
    }
    
    return 0;
}