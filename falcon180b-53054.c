//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define KEY "supersecretkey"

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void encrypt(int *data, int size) {
    int i, j, k;
    int key_index = 0;
    for (i = 0; i < size; i++) {
        key_index = (key_index + data[i] + 13) % 26;
        data[i] = (data[i] + key_index - 13) % 26;
    }
}

void decrypt(int *data, int size) {
    int i, j, k;
    int key_index = 0;
    for (i = 0; i < size; i++) {
        key_index = (key_index + data[i] - 13) % 26;
        data[i] = (data[i] - key_index + 26) % 26;
    }
}

int main() {
    int data[SIZE];
    int i;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        data[i] = rand() % 26 + 'a';
    }
    printf("Original message: ");
    for (i = 0; i < SIZE; i++) {
        printf("%c", data[i]);
    }
    printf("\n");

    encrypt(data, SIZE);
    printf("Encrypted message: ");
    for (i = 0; i < SIZE; i++) {
        printf("%c", data[i]);
    }
    printf("\n");

    decrypt(data, SIZE);
    printf("Decrypted message: ");
    for (i = 0; i < SIZE; i++) {
        printf("%c", data[i]);
    }
    printf("\n");

    return 0;
}