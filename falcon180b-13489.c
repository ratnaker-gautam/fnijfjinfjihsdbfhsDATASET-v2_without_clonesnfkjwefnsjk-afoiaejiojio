//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 100
#define MAX_NUM 9999
#define PRIME_NUM 101

int main() {
    int arr[SIZE];
    int i, j, temp, count = 0;
    int sum = 0;
    int a, b;
    int key = 0;

    //Generating random numbers
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % MAX_NUM;
    }

    //Encryption
    for (i = 0; i < SIZE; i++) {
        if (arr[i] < PRIME_NUM) {
            key = 1;
        }
        else {
            key = 0;
        }

        if (key == 1) {
            arr[i] += (arr[i] * arr[i]);
        }
        else {
            arr[i] -= (arr[i] * arr[i]);
        }

        sum += arr[i];
    }

    //Decryption
    for (i = 0; i < SIZE; i++) {
        if (arr[i] < PRIME_NUM) {
            key = 1;
        }
        else {
            key = 0;
        }

        if (key == 1) {
            arr[i] -= (arr[i] * arr[i]);
        }
        else {
            arr[i] += (arr[i] * arr[i]);
        }

        sum -= arr[i];
    }

    printf("Encrypted array: ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    printf("\nDecrypted array: ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}