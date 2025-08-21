//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_OF_BITS 8

// Function to print the bits of a number in a happy style :)
void print_bits(unsigned char num) {
    for (int i = NUM_OF_BITS - 1; i >= 0; i--) {
        if (num & (1 << i)) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

// Function to set a specific bit in a number
unsigned char set_bit(unsigned char num, int bit_pos) {
    return num | (1 << bit_pos);
}

// Function to clear a specific bit in a number
unsigned char clear_bit(unsigned char num, int bit_pos) {
    return num & ~(1 << bit_pos);
}

// Function to toggle a specific bit in a number
unsigned char toggle_bit(unsigned char num, int bit_pos) {
    return num ^ (1 << bit_pos);
}

// Function to check if a specific bit is set in a number
int check_bit(unsigned char num, int bit_pos) {
    return (num & (1 << bit_pos))!= 0;
}

int main() {
    srand(time(NULL));

    // Example usage of bitwise operations in a happy style :)
    unsigned char num = rand() % 256;
    printf("The number is: ");
    print_bits(num);

    num = set_bit(num, 3);
    printf("Setting bit 3: ");
    print_bits(num);

    num = clear_bit(num, 5);
    printf("Clearing bit 5: ");
    print_bits(num);

    num = toggle_bit(num, 7);
    printf("Toggling bit 7: ");
    print_bits(num);

    int bit_pos = rand() % NUM_OF_BITS;
    if (check_bit(num, bit_pos)) {
        printf("Bit %d is set!\n", bit_pos);
    } else {
        printf("Bit %d is not set.\n", bit_pos);
    }

    return 0;
}