//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 64
#define ALPHABET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=~`[]{}|;:,.<>/?\\"

char *generate_key(int length) {
    char *key = (char *) malloc(length + 1);
    for (int i = 0; i < length; i++) {
        key[i] = ALPHABET[rand() % strlen(ALPHABET)];
    }
    key[length] = '\0';
    return key;
}

char *encrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    char *result = (char *) malloc(message_length + 1);
    for (int i = 0; i < message_length; i++) {
        result[i] = message[i] ^ key[i % key_length];
    }
    result[message_length] = '\0';
    return result;
}

char *decrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    char *result = (char *) malloc(message_length + 1);
    for (int i = 0; i < message_length; i++) {
        result[i] = message[i] ^ key[i % key_length];
    }
    result[message_length] = '\0';
    return result;
}

int main() {
    srand(time(NULL));
    char *message = "The quick brown fox jumps over the lazy dog. ";
    int key_length = rand() % (SIZE - 5) + 5;
    char *key = generate_key(key_length);
    char *encrypted_message = encrypt(message, key);
    printf("Encrypted message: %s\n", encrypted_message);
    char *decrypted_message = decrypt(encrypted_message, key);
    printf("Decrypted message: %s\n", decrypted_message);
    free(encrypted_message);
    free(decrypted_message);
    free(key);
    return 0;
}