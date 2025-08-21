//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: active
#include <stdio.h>

// Function to set a specific bit
unsigned int setBit(unsigned int num, int bitPosition) {
    return num | (1 << bitPosition);
}

// Function to clear a specific bit
unsigned int clearBit(unsigned int num, int bitPosition) {
    return num & ~(1 << bitPosition);
}

// Function to toggle a specific bit
unsigned int toggleBit(unsigned int num, int bitPosition) {
    return num ^ (1 << bitPosition);
}

// Function to check if a specific bit is set
int isBitSet(unsigned int num, int bitPosition) {
    return (num & (1 << bitPosition)) != 0;
}

// Function to display binary representation of a number
void displayBinary(unsigned int num) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
        if (i % 4 == 0) {
            printf(" ");
        }
    }
    printf("\n");
}

// Function to demonstrate color mixing using RGB values
void colorMixingExample() {
    unsigned int red = 0b11100000;   // Red component (RGB)
    unsigned int green = 0b00011100; // Green component (RGB)
    unsigned int blue = 0b00000011;  // Blue component (RGB)

    unsigned int color = (red | green | blue);

    printf("Mixed Color in Binary: ");
    displayBinary(color);
    
    printf("Mixed Color in Decimal: %d\n", color);
}

// Main function
int main() {
    unsigned int number = 0; // Starting with 0
    int bitPosition;

    printf("Initial Number in Binary: ");
    displayBinary(number);
    
    // Setting bits
    for (bitPosition = 0; bitPosition < 4; bitPosition++) {
        number = setBit(number, bitPosition);
        printf("After setting bit %d: ", bitPosition);
        displayBinary(number);
    }

    // Clearing bits
    for (bitPosition = 2; bitPosition < 4; bitPosition++) {
        number = clearBit(number, bitPosition);
        printf("After clearing bit %d: ", bitPosition);
        displayBinary(number);
    }

    // Toggling bits
    for (bitPosition = 0; bitPosition < 4; bitPosition++) {
        number = toggleBit(number, bitPosition);
        printf("After toggling bit %d: ", bitPosition);
        displayBinary(number);
    }

    // Checking bits
    for (bitPosition = 0; bitPosition < 4; bitPosition++) {
        if (isBitSet(number, bitPosition)) {
            printf("Bit %d is set.\n", bitPosition);
        } else {
            printf("Bit %d is not set.\n", bitPosition);
        }
    }

    // Color mixing demonstration
    printf("\n--- Color Mixing Example ---\n");
    colorMixingExample();

    return 0;
}