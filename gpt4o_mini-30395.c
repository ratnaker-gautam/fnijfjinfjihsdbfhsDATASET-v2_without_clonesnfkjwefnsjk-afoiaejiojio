//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 256
#define BUFFER_SIZE 1024

void generate_key(char *key, const char *passphrase) {
    int i, j;
    for(i = 0, j = 0; i < KEY_SIZE; i++, j++) {
        if (j == strlen(passphrase)) {
            j = 0;  // Reset j when the end of passphrase is reached
        }
        key[i] = passphrase[j] ^ (i % 256);  // XOR with index to create variations
    }
}

void encrypt(const char *message, char *encrypted_msg, const char *key) {
    for(int i = 0; i < strlen(message); i++) {
        encrypted_msg[i] = message[i] ^ key[i % KEY_SIZE];  // XOR encryption
    }
    encrypted_msg[strlen(message)] = '\0';  // Null-terminate the encrypted message
}

void decrypt(const char *encrypted_msg, char *decrypted_msg, const char *key) {
    for(int i = 0; i < strlen(encrypted_msg); i++) {
        decrypted_msg[i] = encrypted_msg[i] ^ key[i % KEY_SIZE];  // XOR decryption
    }
    decrypted_msg[strlen(encrypted_msg)] = '\0';  // Null-terminate the decrypted message
}

void print_hex(const char *msg, int length) {
    for(int i = 0; i < length; i++) {
        printf("%02x", (unsigned char)msg[i]);
    }
    printf("\n");
}

int main() {
    char passphrase[BUFFER_SIZE];
    char key[KEY_SIZE];
    char message[BUFFER_SIZE];
    char encrypted_msg[BUFFER_SIZE];
    char decrypted_msg[BUFFER_SIZE];

    printf("Enter your passphrase: ");
    fgets(passphrase, sizeof(passphrase), stdin);
    passphrase[strcspn(passphrase, "\n")] = 0;  // Remove trailing newline

    generate_key(key, passphrase);

    printf("Enter the message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0;  // Remove trailing newline

    encrypt(message, encrypted_msg, key);
    printf("Encrypted message in hex: ");
    print_hex(encrypted_msg, strlen(message));

    decrypt(encrypted_msg, decrypted_msg, key);
    printf("Decrypted message: %s\n", decrypted_msg);

    return 0;
}