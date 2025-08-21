//Falcon-180B DATASET v1.0 Category: Encryption ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int shift_amount;
} caesar_cipher;

void generate_key(caesar_cipher* cipher, int key_length) {
    char* key_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int key_size = strlen(key_chars);

    for (int i = 0; i < key_length; i++) {
        int rand_index = rand() % key_size;
        cipher->key[i] = key_chars[rand_index];
    }

    cipher->key_length = key_length;
}

void encrypt_message(caesar_cipher* cipher, char* message) {
    int message_length = strlen(message);

    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);

        if (isalpha(c)) {
            int shift_amount = (cipher->key[i % cipher->key_length] - 'a') % 26;
            char encrypted_c = (c - 'a' + shift_amount) % 26 + 'a';

            message[i] = encrypted_c;
        } else {
            message[i] = c;
        }
    }
}

void decrypt_message(caesar_cipher* cipher, char* message) {
    int message_length = strlen(message);

    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);

        if (isalpha(c)) {
            int shift_amount = (cipher->key[i % cipher->key_length] - 'a') % 26;
            char decrypted_c = (c - 'a' - shift_amount + 26) % 26 + 'a';

            message[i] = decrypted_c;
        } else {
            message[i] = c;
        }
    }
}

int main() {
    caesar_cipher cipher;
    char message[MAX_MESSAGE_LENGTH];

    generate_key(&cipher, rand() % MAX_KEY_LENGTH + 1);

    printf("Enter your message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    encrypt_message(&cipher, message);

    printf("Encrypted message: %s\n", message);

    printf("Enter the encrypted message to decrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    decrypt_message(&cipher, message);

    printf("Decrypted message: %s\n", message);

    return 0;
}