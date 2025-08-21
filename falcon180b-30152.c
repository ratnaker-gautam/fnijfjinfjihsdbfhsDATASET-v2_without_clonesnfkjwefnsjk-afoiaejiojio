//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000
#define KEY_SIZE 16

void generate_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        char c = rand() % 26 + 'a';
        key[i] = c;
    }
}

void encrypt(char* message, char* key, char* encrypted_message) {
    for (int i = 0; i < strlen(message); i++) {
        char c = message[i];
        if (isalpha(c)) {
            c = (c - 'a' + key[i % KEY_SIZE] - 'a') % 26 + 'a';
        }
        encrypted_message[i] = c;
    }
}

void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    for (int i = 0; i < strlen(encrypted_message); i++) {
        char c = encrypted_message[i];
        if (isalpha(c)) {
            c = (c - 'a' + 'z' - key[i % KEY_SIZE] + 'a') % 26 + 'a';
        }
        decrypted_message[i] = c;
    }
}

int main() {
    char message[SIZE];
    char key[KEY_SIZE];
    char encrypted_message[SIZE];
    char decrypted_message[SIZE];

    printf("Enter the message to encrypt: ");
    fgets(message, SIZE, stdin);

    generate_key(key);

    encrypt(message, key, encrypted_message);

    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(encrypted_message, key, decrypted_message);

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}