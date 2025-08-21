//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: artistic
#include <stdio.h>

// function to swap two numbers without using a temporary variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// function to reverse a string using bitwise operations
void reverseString(char* str) {
    int length = strlen(str);
    char* start = str;
    char* end = str + length - 1;

    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

int main() {
    int num1 = 0b10101010;
    int num2 = 0b01010101;
    int result;

    // bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND: %d\n", result);

    // bitwise OR operation
    result = num1 | num2;
    printf("Bitwise OR: %d\n", result);

    // bitwise XOR operation
    result = num1 ^ num2;
    printf("Bitwise XOR: %d\n", result);

    // bitwise NOT operation
    result = ~num1;
    printf("Bitwise NOT: %d\n", result);

    // left shift operation
    result = num1 << 2;
    printf("Left shift by 2: %d\n", result);

    // right shift operation
    result = num1 >> 2;
    printf("Right shift by 2: %d\n", result);

    // swapping two numbers without using a temporary variable
    int num3 = 10;
    int num4 = 20;
    printf("Before swapping: num3 = %d, num4 = %d\n", num3, num4);
    swap(&num3, &num4);
    printf("After swapping: num3 = %d, num4 = %d\n", num3, num4);

    // reversing a string using bitwise operations
    char str[] = "Hello, world!";
    printf("Original string: %s\n", str);
    reverseString(str);
    printf("Reversed string: %s\n", str);

    return 0;
}