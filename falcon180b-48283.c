//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100 // size of the array

int main() {
    int arr[SIZE]; // array to store random numbers
    int i;

    // generate random numbers
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100; // generate a random number between 0 and 99
    }

    // print the original array
    printf("Original array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // encrypt the array
    int key = 7; // encryption key
    for (i = 0; i < SIZE; i++) {
        arr[i] = (arr[i] + key) % 100; // add key and take modulus 100
    }

    // print the encrypted array
    printf("Encrypted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // decrypt the array
    for (i = 0; i < SIZE; i++) {
        arr[i] = (arr[i] - key + 100) % 100; // subtract key and take modulus 100
    }

    // print the decrypted array
    printf("Decrypted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}