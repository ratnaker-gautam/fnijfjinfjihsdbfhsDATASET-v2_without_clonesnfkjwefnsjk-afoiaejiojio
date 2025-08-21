//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: standalone
#include <stdio.h>

// Function to swap two numbers using bitwise XOR operation
void swap(int* a, int* b) {
    *a = *a ^ *b;
    *b = *a ^ *b;
    *a = *a ^ *b;
}

// Function to reverse a given string using bitwise operations
void reverse(char* str) {
    int length = strlen(str);
    char* end = str + length - 1;
    char* start = str;

    while (start < end) {
        // Swap characters at start and end positions
        char temp = *start;
        *start = *end;
        *end = temp;

        // Move start and end pointers towards each other
        start++;
        end--;
    }
}

// Function to check if a number is a power of two using bitwise AND operation
int isPowerOfTwo(int number) {
    if (number <= 0) {
        return 0;
    }

    while (number % 2 == 0) {
        number /= 2;
    }

    return number == 1;
}

int main() {
    int num1 = 10, num2 = 20;
    printf("Before swapping: num1 = %d, num2 = %d\n", num1, num2);
    swap(&num1, &num2);
    printf("After swapping: num1 = %d, num2 = %d\n", num1, num2);

    char str[] = "Hello, World!";
    printf("Original string: %s\n", str);
    reverse(str);
    printf("Reversed string: %s\n", str);

    int num3 = 8;
    printf("Is %d a power of two? %s\n", num3, isPowerOfTwo(num3)? "Yes" : "No");

    return 0;
}