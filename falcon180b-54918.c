//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

void generate_key(int key[], int size) {
    int i;
    srand(time(NULL));
    for (i = 0; i < size; i++) {
        key[i] = rand() % 2;
    }
}

void encrypt(int plaintext[], int key[], int ciphertext[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        if (plaintext[i] == 0) {
            ciphertext[i] = key[i] ^ 0;
        } else {
            ciphertext[i] = key[i] ^ 1;
        }
    }
}

void decrypt(int ciphertext[], int key[], int plaintext[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        if (ciphertext[i] == key[i]) {
            plaintext[i] = 0;
        } else {
            plaintext[i] = 1;
        }
    }
}

void print_array(int array[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int plaintext[SIZE], key[SIZE], ciphertext[SIZE];
    int i;

    // Generate random key
    generate_key(key, SIZE);

    // Encrypt plaintext
    encrypt(plaintext, key, ciphertext, SIZE);

    // Print encrypted message
    printf("Encrypted message:\n");
    print_array(ciphertext, SIZE);

    // Decrypt ciphertext
    decrypt(ciphertext, key, plaintext, SIZE);

    // Print decrypted message
    printf("Decrypted message:\n");
    print_array(plaintext, SIZE);

    return 0;
}