//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: satisfied
#include <stdio.h>

// Function to reverse a number using bitwise operations
int reverse_num(int num) {
    int rev = 0;
    while (num != 0) {
        rev = (rev << 1) | (num & 1);
        num >>= 1;
    }
    return rev;
}

// Function to find the first set bit
int first_set_bit(int num) {
    int i = 0;
    while (num != 0) {
        if (num & 1) {
            return i;
        }
        num >>= 1;
        i++;
    }
    return -1;
}

// Function to find the last set bit
int last_set_bit(int num) {
    int i = 0;
    while (num != 0) {
        if (num & 1) {
            return i;
        }
        num >>= 1;
        i++;
    }
    return -1;
}

int main() {
    int num = 123456789;

    // Reverse the number using bitwise operations
    int rev = reverse_num(num);
    printf("Reversed number: %d\n", rev);

    // Find the first set bit
    int first_bit = first_set_bit(num);
    printf("First set bit: %d\n", first_bit);

    // Find the last set bit
    int last_bit = last_set_bit(num);
    printf("Last set bit: %d\n", last_bit);

    return 0;
}