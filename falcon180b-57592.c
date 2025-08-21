//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26

char alphabet[] = "abcdefghijklmnopqrstuvwxyz";
char reverse_alphabet[] = "zyxwvutsrqponmlkjihgfedcba";

void generate_key(char* key, int key_size) {
    for(int i = 0; i < key_size; i++) {
        key[i] = alphabet[rand() % ALPHABET_SIZE];
    }
}

void encrypt(char* message, char* key, char* encrypted_message) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int encrypted_message_length = message_length + key_length;

    for(int i = 0; i < message_length; i++) {
        char current_char = tolower(message[i]);
        int current_char_index = current_char - 'a';
        int key_index = current_char_index % key_length;
        char encrypted_char = 'a' + (current_char_index + key_index) % ALPHABET_SIZE;

        encrypted_message[i] = encrypted_char;
    }

    for(int i = message_length; i < encrypted_message_length; i++) {
        encrypted_message[i] = key[i - message_length];
    }
}

void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);
    int decrypted_message_length = encrypted_message_length - key_length;

    for(int i = 0; i < encrypted_message_length; i++) {
        char current_char = encrypted_message[i];
        int current_char_index = current_char - 'a';
        int key_index = current_char_index % key_length;
        char decrypted_char = 'a' + (current_char_index - key_index + 26) % ALPHABET_SIZE;

        decrypted_message[i] = decrypted_char;
    }
}

int main() {
    char message[] = "Hello, world!";
    char key[] = "secretkey";
    char encrypted_message[strlen(message) + strlen(key)];
    char decrypted_message[strlen(message)];

    generate_key(key, strlen(key));

    encrypt(message, key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(encrypted_message, key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}