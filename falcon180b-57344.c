//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 16

void generate_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

char encrypt(char plaintext, char key) {
    return (plaintext + key - 'a' + 26) % 26 + 'a';
}

char decrypt(char ciphertext, char key) {
    return (ciphertext - key - 'a' + 26) % 26 + 'a';
}

void encrypt_message(char* message, char* key) {
    for (int i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            message[i] = encrypt(message[i], key[i % SIZE]);
        }
    }
}

void decrypt_message(char* message, char* key) {
    for (int i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            message[i] = decrypt(message[i], key[i % SIZE]);
        }
    }
}

int main() {
    char message[1000];
    char key[SIZE];

    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);

    generate_key(key);

    encrypt_message(message, key);

    printf("Encrypted message: %s\n", message);

    decrypt_message(message, key);

    printf("Decrypted message: %s\n", message);

    return 0;
}