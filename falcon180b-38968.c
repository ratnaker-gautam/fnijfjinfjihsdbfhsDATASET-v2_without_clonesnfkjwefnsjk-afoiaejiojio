//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];
} Cipher;

void generate_key(Cipher* cipher) {
    char key[MAX_KEY_LENGTH];
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
    strcpy(cipher->key, key);
}

void encrypt_message(Cipher* cipher) {
    int message_length = strlen(cipher->message);
    int key_length = strlen(cipher->key);
    for (int i = 0; i < message_length; i++) {
        char message_char = toupper(cipher->message[i]);
        char key_char = toupper(cipher->key[i % key_length]);
        int offset = (key_char - 'A') % 26;
        cipher->encrypted_message[i] = (((message_char - 'A') + offset) % 26) + 'A';
    }
    cipher->encrypted_message[message_length] = '\0';
}

void decrypt_message(Cipher* cipher) {
    int message_length = strlen(cipher->encrypted_message);
    int key_length = strlen(cipher->key);
    for (int i = 0; i < message_length; i++) {
        char encrypted_char = toupper(cipher->encrypted_message[i]);
        char key_char = toupper(cipher->key[i % key_length]);
        int offset = (key_char - 'A') % 26;
        cipher->decrypted_message[i] = (((encrypted_char - 'A') - offset + 26) % 26) + 'A';
    }
    cipher->decrypted_message[message_length] = '\0';
}

int main() {
    Cipher cipher;
    generate_key(&cipher);
    printf("Key: %s\n", cipher.key);
    printf("Enter message to encrypt: ");
    scanf("%s", cipher.message);
    encrypt_message(&cipher);
    printf("Encrypted message: %s\n", cipher.encrypted_message);
    printf("Decrypted message: %s\n", cipher.decrypted_message);
    return 0;
}