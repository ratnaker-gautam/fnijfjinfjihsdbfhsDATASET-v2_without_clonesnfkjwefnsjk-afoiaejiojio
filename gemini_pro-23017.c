//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: rigorous
#include <stdio.h>
#include <inttypes.h>

// Function to check if a number is a power of 2
uint8_t is_power_of_2(uint64_t n) {
    return (n != 0) && ((n & (n - 1)) == 0);
}

// Function to check if a number is odd
uint8_t is_odd(uint64_t n) {
    return (n & 1) == 1;
}

// Function to check if a number is even
uint8_t is_even(uint64_t n) {
    return (n & 1) == 0;
}

// Function to check if a number is negative
uint8_t is_negative(int64_t n) {
    return (n < 0);
}

// Function to check if a number is positive
uint8_t is_positive(int64_t n) {
    return (n > 0);
}

// Function to check if a number is zero
uint8_t is_zero(int64_t n) {
    return (n == 0);
}

// Function to check if a number is non-zero
uint8_t is_non_zero(int64_t n) {
    return (n != 0);
}

// Function to check if a number is divisible by 3
uint8_t is_divisible_by_3(uint64_t n) {
    return ((n % 3) == 0);
}

// Function to check if a number is divisible by 5
uint8_t is_divisible_by_5(uint64_t n) {
    return ((n % 5) == 0);
}

// Function to check if a number is divisible by 15
uint8_t is_divisible_by_15(uint64_t n) {
    return ((n % 15) == 0);
}

int main() {
    // Initialize a variable with a large value (2^63 - 1)
    uint64_t n = UINT64_MAX;
    
    // Test various conditions
    printf("Is n a power of 2? %d\n", is_power_of_2(n));
    printf("Is n odd? %d\n", is_odd(n));
    printf("Is n even? %d\n", is_even(n));
    printf("Is n negative? %d\n", is_negative(n));
    printf("Is n positive? %d\n", is_positive(n));
    printf("Is n zero? %d\n", is_zero(n));
    printf("Is n non-zero? %d\n", is_non_zero(n));
    printf("Is n divisible by 3? %d\n", is_divisible_by_3(n));
    printf("Is n divisible by 5? %d\n", is_divisible_by_5(n));
    printf("Is n divisible by 15? %d\n", is_divisible_by_15(n));
    
    // Reset n to a different value
    n = 1234567890;
    
    // Test various conditions again
    printf("Is n a power of 2? %d\n", is_power_of_2(n));
    printf("Is n odd? %d\n", is_odd(n));
    printf("Is n even? %d\n", is_even(n));
    printf("Is n negative? %d\n", is_negative(n));
    printf("Is n positive? %d\n", is_positive(n));
    printf("Is n zero? %d\n", is_zero(n));
    printf("Is n non-zero? %d\n", is_non_zero(n));
    printf("Is n divisible by 3? %d\n", is_divisible_by_3(n));
    printf("Is n divisible by 5? %d\n", is_divisible_by_5(n));
    printf("Is n divisible by 15? %d\n", is_divisible_by_15(n));
    
    return 0;
}