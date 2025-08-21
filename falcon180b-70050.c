//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define LENGTH 1000
#define KEY_LENGTH 16
#define CHARSET_LENGTH 62

char charset[CHARSET_LENGTH] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";

int generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = charset[rand() % CHARSET_LENGTH];
    }
    return 0;
}

int encrypt(char *message, char *key) {
    int i, j, k;
    char encrypted_message[LENGTH];
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            encrypted_message[j++] = (message[i] + key[i % KEY_LENGTH] - 65) % 26 + 65;
        } else {
            encrypted_message[j++] = message[i];
        }
    }
    encrypted_message[j] = '\0';
    strcpy(message, encrypted_message);
    return 0;
}

int decrypt(char *message, char *key) {
    int i, j, k;
    char decrypted_message[LENGTH];
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            decrypted_message[j++] = (message[i] - key[i % KEY_LENGTH] - 65 + 26) % 26 + 65;
        } else {
            decrypted_message[j++] = message[i];
        }
    }
    decrypted_message[j] = '\0';
    strcpy(message, decrypted_message);
    return 0;
}

int main() {
    char message[LENGTH];
    char key[KEY_LENGTH];
    int i;
    printf("Enter a message: ");
    fgets(message, LENGTH, stdin);
    printf("Enter a key: ");
    fgets(key, KEY_LENGTH, stdin);
    generate_key(key);
    encrypt(message, key);
    printf("Encrypted message: %s\n", message);
    decrypt(message, key);
    printf("Decrypted message: %s\n", message);
    return 0;
}