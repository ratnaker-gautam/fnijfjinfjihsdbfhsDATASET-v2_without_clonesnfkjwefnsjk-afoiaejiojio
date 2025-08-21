//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: calm
#include <stdio.h>

// Function to display the bits of an integer
void displayBits(unsigned int n) {
    for (int i = sizeof(n) * 8 - 1; i >= 0; i--) {
        putchar((n & (1U << i)) ? '1' : '0');
        if (i % 8 == 0) putchar(' '); // Provide space every byte
    }
    printf("\n");
}

// Function to set a bit at a specific position
unsigned int setBit(unsigned int num, int pos) {
    return num | (1U << pos);
}

// Function to clear a bit at a specific position
unsigned int clearBit(unsigned int num, int pos) {
    return num & ~(1U << pos);
}

// Function to toggle a bit at a specific position
unsigned int toggleBit(unsigned int num, int pos) {
    return num ^ (1U << pos);
}

// Function to check if a bit at a specific position is set
int isBitSet(unsigned int num, int pos) {
    return (num & (1U << pos)) != 0;
}

int main() {
    unsigned int number = 0; // Start with the number 0
    int bitPosition;
    char option;

    printf("Welcome to the Bitwise Operations Program!\n");
    
    while (1) {
        printf("\nCurrent Number: %u\n", number);
        printf("Binary Representation: ");
        displayBits(number);
        printf("\n");
        
        printf("Choose an operation:\n");
        printf("1. Set a bit\n");
        printf("2. Clear a bit\n");
        printf("3. Toggle a bit\n");
        printf("4. Check if a bit is set\n");
        printf("5. Exit\n");
        printf("Enter your choice (1-5): ");
        scanf(" %c", &option);

        switch (option) {
            case '1':
                printf("Enter the bit position to set (0-31): ");
                scanf("%d", &bitPosition);
                if (bitPosition < 0 || bitPosition > 31) {
                    printf("Invalid position! Please enter a position between 0 and 31.\n");
                } else {
                    number = setBit(number, bitPosition);
                    printf("Bit %d set. New Number: %u\n", bitPosition, number);
                }
                break;

            case '2':
                printf("Enter the bit position to clear (0-31): ");
                scanf("%d", &bitPosition);
                if (bitPosition < 0 || bitPosition > 31) {
                    printf("Invalid position! Please enter a position between 0 and 31.\n");
                } else {
                    number = clearBit(number, bitPosition);
                    printf("Bit %d cleared. New Number: %u\n", bitPosition, number);
                }
                break;

            case '3':
                printf("Enter the bit position to toggle (0-31): ");
                scanf("%d", &bitPosition);
                if (bitPosition < 0 || bitPosition > 31) {
                    printf("Invalid position! Please enter a position between 0 and 31.\n");
                } else {
                    number = toggleBit(number, bitPosition);
                    printf("Bit %d toggled. New Number: %u\n", bitPosition, number);
                }
                break;

            case '4':
                printf("Enter the bit position to check (0-31): ");
                scanf("%d", &bitPosition);
                if (bitPosition < 0 || bitPosition > 31) {
                    printf("Invalid position! Please enter a position between 0 and 31.\n");
                } else {
                    if (isBitSet(number, bitPosition)) {
                        printf("Bit %d is set.\n", bitPosition);
                    } else {
                        printf("Bit %d is not set.\n", bitPosition);
                    }
                }
                break;

            case '5':
                printf("Exiting the program. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Please select a number between 1 and 5.\n");
                break;
        }
    }

    return 0; // In case of emergency - though unreachable due to while(1)
}