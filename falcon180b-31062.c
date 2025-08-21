//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int *keys;
    int size;
} PublicKey;

PublicKey generate_keys() {
    PublicKey key;
    int i;
    key.size = 0;
    key.keys = malloc(MAX_SIZE * sizeof(int));
    if (key.keys == NULL) {
        printf("Error: Could not allocate memory.\n");
        exit(1);
    }
    for (i = 0; i < MAX_SIZE; i++) {
        key.keys[i] = rand() % 10;
        key.size++;
    }
    return key;
}

int encrypt(int plaintext, PublicKey key) {
    int i;
    for (i = 0; i < key.size; i++) {
        plaintext = (plaintext * key.keys[i]) % 10;
    }
    return plaintext;
}

int decrypt(int ciphertext, PublicKey key) {
    int i, product = 1;
    for (i = key.size - 1; i >= 0; i--) {
        product = (product * key.keys[i]) % 10;
    }
    return (ciphertext * product) % 10;
}

int main() {
    PublicKey public_key;
    int plaintext, ciphertext, decrypted_text;

    public_key = generate_keys();

    printf("Public Key:\n");
    for (int i = 0; i < public_key.size; i++) {
        printf("%d ", public_key.keys[i]);
    }
    printf("\n");

    printf("Enter a plaintext message:\n");
    scanf("%d", &plaintext);

    ciphertext = encrypt(plaintext, public_key);
    printf("Ciphertext: %d\n", ciphertext);

    decrypted_text = decrypt(ciphertext, public_key);
    printf("Decrypted Text: %d\n", decrypted_text);

    return 0;
}