//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random boolean value
bool rand_bool() {
    return rand() % 2 == 0;
}

// Function to swap the values of two variables without using a temporary variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse a string without using any built-in functions
void reverse_string(char* str, int len) {
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to perform bitwise operations on two integers
void bitwise_ops(int num1, int num2) {
    printf("Bitwise AND: %d\n", num1 & num2);
    printf("Bitwise OR: %d\n", num1 | num2);
    printf("Bitwise XOR: %d\n", num1 ^ num2);
    printf("Bitwise NOT: %d\n", ~num1);
    printf("Left shift: %d\n", num1 << 2);
    printf("Right shift: %d\n", num1 >> 2);
}

int main() {
    srand(time(NULL));

    // Example usage of rand_int() and rand_bool()
    int random_number = rand_int(1, 10);
    bool random_bool = rand_bool();

    printf("Random number between 1 and 10: %d\n", random_number);
    printf("Random boolean value: %s\n", random_bool? "true" : "false");

    // Example usage of swap()
    int a = 5;
    int b = 10;
    swap(&a, &b);
    printf("After swapping, a = %d and b = %d\n", a, b);

    // Example usage of reverse_string()
    char str[] = "Hello, world!";
    int len = strlen(str);
    reverse_string(str, len);
    printf("Reversed string: %s\n", str);

    // Example usage of bitwise_ops()
    int num1 = 5;
    int num2 = 3;
    bitwise_ops(num1, num2);

    return 0;
}