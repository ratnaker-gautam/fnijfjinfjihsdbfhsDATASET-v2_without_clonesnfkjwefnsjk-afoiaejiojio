//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: expert-level
#include <stdio.h>
#include <stdint.h>

void printBinary(uint32_t num) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
        if (i % 4 == 0) {
            printf(" "); // Add space for readability
        }
    }
    printf("\n");
}

uint32_t setBit(uint32_t num, int bitPosition) {
    return num | (1 << bitPosition);
}

uint32_t clearBit(uint32_t num, int bitPosition) {
    return num & ~(1 << bitPosition);
}

uint32_t toggleBit(uint32_t num, int bitPosition) {
    return num ^ (1 << bitPosition);
}

int getBit(uint32_t num, int bitPosition) {
    return (num >> bitPosition) & 1;
}

uint32_t countSetBits(uint32_t num) {
    uint32_t count = 0;
    while (num) {
        count += num & 1;
        num >>= 1;
    }
    return count;
}

uint32_t swap(uint32_t num, int bit1, int bit2) {
    if (getBit(num, bit1) != getBit(num, bit2)) {
        num = toggleBit(num, bit1);
        num = toggleBit(num, bit2);
    }
    return num;
}

uint32_t reverseBits(uint32_t num) {
    uint32_t reversedNum = 0;
    for (int i = 0; i < 32; i++) {
        reversedNum <<= 1;
        reversedNum |= (num & 1);
        num >>= 1;
    }
    return reversedNum;
}

void displayBitwiseOperations(uint32_t a, uint32_t b) {
    printf("a = ");
    printBinary(a);
    printf("b = ");
    printBinary(b);
    
    printf("a & b = ");
    printBinary(a & b);
    
    printf("a | b = ");
    printBinary(a | b);
    
    printf("a ^ b = ");
    printBinary(a ^ b);
    
    printf("~a = ");
    printBinary(~a);

    printf("a << 1 = ");
    printBinary(a << 1);

    printf("b >> 1 = ");
    printBinary(b >> 1);
}

int main() {
    uint32_t num = 0b10101010; // Example number
    printf("Original number: ");
    printBinary(num);
    
    // Set bits
    printf("Setting bit 7: ");
    num = setBit(num, 7);
    printBinary(num);
    
    // Clear bits
    printf("Clearing bit 1: ");
    num = clearBit(num, 1);
    printBinary(num);
    
    // Toggle bits
    printf("Toggling bit 4: ");
    num = toggleBit(num, 4);
    printBinary(num);
    
    // Get bit status
    printf("Bit status at 2: %d\n", getBit(num, 2));

    // Count set bits
    printf("Count of set bits: %d\n", countSetBits(num));

    // Swap
    printf("Swapping bits 0 and 6: ");
    num = swap(num, 0, 6);
    printBinary(num);

    // Reverse bits
    printf("Reversed bits: ");
    uint32_t reversed = reverseBits(num);
    printBinary(reversed);

    // Display bitwise operations
    uint32_t a = 0b101001110011;
    uint32_t b = 0b110011001100;
    printf("Bitwise operations for a and b:\n");
    displayBitwiseOperations(a, b);

    return 0;
}