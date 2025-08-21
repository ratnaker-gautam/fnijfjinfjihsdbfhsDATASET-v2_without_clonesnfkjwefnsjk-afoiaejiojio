//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: configurable
#include <stdio.h>

// Function to swap two variables without using a third variable
void swap(int *a, int *b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse a number using bitwise operations
int reverse(int n) {
    int reversed = 0;
    while (n!= 0) {
        reversed = (reversed << 1) | (n & 1);
        n >>= 1;
    }
    return reversed;
}

// Function to set a bit at a specific position
void set_bit(int *num, int pos) {
    *num |= (1 << pos);
}

// Function to clear a bit at a specific position
void clear_bit(int *num, int pos) {
    *num &= ~(1 << pos);
}

// Function to check if a bit is set at a specific position
int check_bit(int num, int pos) {
    return (num & (1 << pos))!= 0;
}

// Function to count the number of set bits in a number
int count_bits(int num) {
    int count = 0;
    while (num!= 0) {
        count++;
        num &= (num - 1);
    }
    return count;
}

int main() {
    int num1 = 10, num2 = 20;
    printf("Before swapping: num1 = %d, num2 = %d\n", num1, num2);
    swap(&num1, &num2);
    printf("After swapping: num1 = %d, num2 = %d\n", num1, num2);

    int n = 12345;
    int reversed_n = reverse(n);
    printf("Reversed number: %d\n", reversed_n);

    int bit_pos = 2;
    set_bit(&n, bit_pos);
    printf("Number after setting bit at position %d: %d\n", bit_pos, n);

    clear_bit(&n, bit_pos);
    printf("Number after clearing bit at position %d: %d\n", bit_pos, n);

    int bit_is_set = check_bit(n, bit_pos);
    printf("Is bit set at position %d? %s\n", bit_pos, bit_is_set? "Yes" : "No");

    int num_bits = count_bits(n);
    printf("Number of set bits in %d: %d\n", n, num_bits);

    return 0;
}