//Falcon2-11B DATASET v1.0 Category: Bitwise operations ; Style: single-threaded
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define SIZE 10

int main()
{
    int arr[SIZE];
    int i, j, k, result;

    for(i=0; i<SIZE; i++)
    {
        arr[i] = rand() % 100;
    }

    printf("Array before bitwise operation:\n");
    for(i=0; i<SIZE; i++)
    {
        printf("%d\t", arr[i]);
    }
    printf("\n");

    // Bitwise AND operation
    for(i=0; i<SIZE; i++)
    {
        result = arr[i] & arr[i];
        printf("Bitwise AND of %d and %d is %d\n", arr[i], arr[i], result);
    }

    // Bitwise OR operation
    for(i=0; i<SIZE; i++)
    {
        result = arr[i] | arr[i];
        printf("Bitwise OR of %d and %d is %d\n", arr[i], arr[i], result);
    }

    // Bitwise XOR operation
    for(i=0; i<SIZE; i++)
    {
        result = arr[i] ^ arr[i];
        printf("Bitwise XOR of %d and %d is %d\n", arr[i], arr[i], result);
    }

    // Bitwise NOT operation
    for(i=0; i<SIZE; i++)
    {
        result = ~arr[i];
        printf("Bitwise NOT of %d is %d\n", arr[i], result);
    }

    printf("\nArray after bitwise operation:\n");
    for(i=0; i<SIZE; i++)
    {
        printf("%d\t", arr[i]);
    }
    printf("\n");

    return 0;
}