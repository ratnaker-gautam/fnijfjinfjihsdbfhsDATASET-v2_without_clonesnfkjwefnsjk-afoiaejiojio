//Falcon-180B DATASET v1.0 Category: Encryption ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 256
#define KEY_SIZE 32

void generate_key(char* key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
}

void encrypt(char* message, char* key, char* result) {
    int message_length = strlen(message);
    int key_index = 0;
    for (int i = 0; i < message_length; i++) {
        char message_char = toupper(message[i]);
        char key_char = toupper(key[key_index % KEY_SIZE]);
        result[i] = ((message_char - 65) + (key_char - 65)) % 26 + 65;
        key_index++;
    }
}

void decrypt(char* message, char* key, char* result) {
    int message_length = strlen(message);
    int key_index = 0;
    for (int i = 0; i < message_length; i++) {
        char message_char = message[i];
        char key_char = toupper(key[key_index % KEY_SIZE]);
        result[i] = ((message_char - 65 - (key_char - 65)) % 26 + 26) % 26 + 65;
        key_index++;
    }
}

int main() {
    char message[SIZE];
    char key[KEY_SIZE];
    char result[SIZE];

    printf("Enter a message to encrypt: ");
    fgets(message, SIZE, stdin);

    generate_key(key);

    encrypt(message, key, result);

    printf("Encrypted message: %s\n", result);

    decrypt(result, key, result);

    printf("Decrypted message: %s\n", result);

    return 0;
}