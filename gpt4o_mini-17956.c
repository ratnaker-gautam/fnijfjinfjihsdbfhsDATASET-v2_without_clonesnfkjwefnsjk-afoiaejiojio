//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SHAPES 5

void printShape(int shape) {
    printf("Current Shape: ");
    switch (shape) {
        case 0b00001:
            printf(" * \n"); break; // Square
        case 0b00010:
            printf(" **\n * \n"); break; // Triangle
        case 0b00100:
            printf("  *\n ***\n  *\n"); break; // Diamond
        case 0b01000:
            printf(" * * *\n* * * * *\n * * *\n"); break; // Hourglass
        case 0b10000:
            printf("  *  \n *****\n  *  \n"); break; // Cross
        default:
            printf("Unknown shape.\n");
    }
}

int shiftLeft(int shape) {
    return shape << 1;
}

int shiftRight(int shape) {
    return shape >> 1;
}

int toggleShape(int shape) {
    return ~shape & 0b11111; // Toggle only 5 bits
}

int main() {
    srand(time(NULL));
    int currentShape = 0b00001; // Start with first shape
    char choice;
    
    printf("Welcome to the Shape Shifter Game!\n");
    
    while (1) {
        printShape(currentShape);
        
        printf("Choose an operation:\n");
        printf("1. Shift Left (<<)\n");
        printf("2. Shift Right (>>)\n");
        printf("3. Toggle Shape (~)\n");
        printf("4. Reset Shape\n");
        printf("5. Exit\n");
        printf("Your choice: ");
        choice = getchar();
        getchar(); // Consume newline
        
        switch (choice) {
            case '1':
                currentShape = shiftLeft(currentShape);
                if (currentShape > 0b11111) currentShape = 0b00001; // Wrap around
                break;
            case '2':
                currentShape = shiftRight(currentShape);
                if (currentShape < 0b00001) currentShape = 0b10000; // Wrap around
                break;
            case '3':
                currentShape = toggleShape(currentShape);
                if (currentShape > 0b11111) currentShape = 0b00001; // Wrap around
                break;
            case '4':
                currentShape = 0b00001; // Reset to first shape
                break;
            case '5':
                printf("Exiting the Shape Shifter Game. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
        while (getchar() != '\n'); // Clear buffer
    }
    
    return 0;
}