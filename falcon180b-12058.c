//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Alan Turing
#include <stdio.h>

// Function to swap two numbers without using a temporary variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse a string using bitwise operations
void reverse(char* str, int length) {
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    int num1 = 0b101010, num2 = 0b011001;
    int result;

    // Bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND: %d\n", result);

    // Bitwise OR operation
    result = num1 | num2;
    printf("Bitwise OR: %d\n", result);

    // Bitwise XOR operation
    result = num1 ^ num2;
    printf("Bitwise XOR: %d\n", result);

    // Bitwise NOT operation
    result = ~num1;
    printf("Bitwise NOT: %d\n", result);

    // Bitwise left shift operation
    result = num1 << 2;
    printf("Bitwise left shift by 2: %d\n", result);

    // Bitwise right shift operation
    result = num1 >> 2;
    printf("Bitwise right shift by 2: %d\n", result);

    // Swap two numbers without using a temporary variable
    int num3 = 10, num4 = 20;
    swap(&num3, &num4);
    printf("Swapped numbers: num3 = %d, num4 = %d\n", num3, num4);

    // Reverse a string using bitwise operations
    char str[] = "Alan Turing";
    reverse(str, strlen(str));
    printf("Reversed string: %s\n", str);

    return 0;
}