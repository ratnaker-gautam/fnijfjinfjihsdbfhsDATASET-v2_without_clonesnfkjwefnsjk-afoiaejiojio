//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: expert-level
#include <stdio.h>

/* Function to swap two variables without using a third variable */
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

/* Function to reverse a string */
void reverse(char* str, int length) {
    char* start = str;
    char* end = str + length - 1;

    while (start < end) {
        char temp = *start;
        *start++ = *end;
        *end-- = temp;
    }
}

/* Function to check if a number is a power of two */
int is_power_of_two(int n) {
    if (n == 0) {
        return 0;
    }

    while (n!= 1) {
        if (n % 2!= 0) {
            return 0;
        }

        n /= 2;
    }

    return 1;
}

/* Function to count the number of set bits in an integer */
int count_set_bits(int n) {
    int count = 0;

    while (n!= 0) {
        if (n & 1) {
            count++;
        }

        n >>= 1;
    }

    return count;
}

int main() {
    int num1 = 10, num2 = 20;
    char str[] = "Hello, World!";
    int length = strlen(str);

    /* Swap two variables without using a third variable */
    printf("Before swapping: num1 = %d, num2 = %d\n", num1, num2);
    swap(&num1, &num2);
    printf("After swapping: num1 = %d, num2 = %d\n", num1, num2);

    /* Reverse a string */
    printf("Original string: %s\n", str);
    reverse(str, length);
    printf("Reversed string: %s\n", str);

    /* Check if a number is a power of two */
    printf("is_power_of_two(10): %d\n", is_power_of_two(10));
    printf("is_power_of_two(20): %d\n", is_power_of_two(20));

    /* Count the number of set bits in an integer */
    printf("count_set_bits(10): %d\n", count_set_bits(10));
    printf("count_set_bits(20): %d\n", count_set_bits(20));

    return 0;
}