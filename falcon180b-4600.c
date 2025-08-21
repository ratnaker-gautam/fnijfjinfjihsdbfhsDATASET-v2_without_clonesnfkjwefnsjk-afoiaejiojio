//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define BIT_WIDTH 32

// function to count the number of set bits in an integer
int count_bits(unsigned int n) {
    int count = 0;
    while (n) {
        if (n & 1) {
            count++;
        }
        n >>= 1;
    }
    return count;
}

// function to reverse the bits of an integer
unsigned int reverse_bits(unsigned int n) {
    unsigned int reversed = 0;
    for (int i = 0; i < BIT_WIDTH; i++) {
        reversed |= (n & 1) << (BIT_WIDTH - 1 - i);
        n >>= 1;
    }
    return reversed;
}

// function to set the nth bit of an integer
unsigned int set_bit(unsigned int n, int position) {
    return n | (1 << position);
}

// function to clear the nth bit of an integer
unsigned int clear_bit(unsigned int n, int position) {
    return n & ~(1 << position);
}

// function to toggle the nth bit of an integer
unsigned int toggle_bit(unsigned int n, int position) {
    return n ^ (1 << position);
}

// function to check if the nth bit of an integer is set
int check_bit(unsigned int n, int position) {
    return (n & (1 << position))!= 0;
}

int main() {
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b01100110;

    int num1_bits = count_bits(num1);
    int num2_bits = count_bits(num2);

    printf("Number of set bits in num1: %d\n", num1_bits);
    printf("Number of set bits in num2: %d\n", num2_bits);

    unsigned int reversed_num1 = reverse_bits(num1);
    unsigned int reversed_num2 = reverse_bits(num2);

    printf("Reversed num1: %u\n", reversed_num1);
    printf("Reversed num2: %u\n", reversed_num2);

    unsigned int set_bit_num1 = set_bit(num1, 3);
    unsigned int clear_bit_num1 = clear_bit(num1, 4);
    unsigned int toggle_bit_num1 = toggle_bit(num1, 2);

    printf("Set bit 3 in num1: %u\n", set_bit_num1);
    printf("Clear bit 4 in num1: %u\n", clear_bit_num1);
    printf("Toggle bit 2 in num1: %u\n", toggle_bit_num1);

    int bit2_set_in_num1 = check_bit(num1, 2);
    int bit3_set_in_num1 = check_bit(num1, 3);

    printf("Is bit 2 set in num1? %s\n", bit2_set_in_num1? "Yes" : "No");
    printf("Is bit 3 set in num1? %s\n", bit3_set_in_num1? "Yes" : "No");

    return 0;
}