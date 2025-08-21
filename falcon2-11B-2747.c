//Falcon2-11B DATASET v1.0 Category: Bitwise operations ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Create an array of integers
    int arr[5] = {1, 2, 3, 4, 5};

    // Declare a variable to hold the result of the bitwise operation
    int result = 0;

    // Perform bitwise AND operation on each element in the array
    for (int i = 0; i < 5; i++) {
        result = arr[i] & result;
    }

    // Perform bitwise OR operation on each element in the array
    for (int i = 0; i < 5; i++) {
        result = arr[i] | result;
    }

    // Perform bitwise XOR operation on each element in the array
    for (int i = 0; i < 5; i++) {
        result = arr[i] ^ result;
    }

    // Perform bitwise NOT operation on each element in the array
    for (int i = 0; i < 5; i++) {
        result = ~arr[i];
    }

    // Print the result of the bitwise operation for each element in the array
    printf("Bitwise AND: %d\n", result);
    result = 0;

    for (int i = 0; i < 5; i++) {
        result = arr[i] | result;
    }

    printf("Bitwise OR: %d\n", result);
    result = 0;

    for (int i = 0; i < 5; i++) {
        result = arr[i] ^ result;
    }

    printf("Bitwise XOR: %d\n", result);
    result = 0;

    for (int i = 0; i < 5; i++) {
        result = ~arr[i];
    }

    printf("Bitwise NOT: %d\n", result);

    // Print the final value of the variable
    printf("Final value: %d\n", result);

    return 0;
}