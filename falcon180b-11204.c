//Falcon-180B DATASET v1.0 Category: Encryption ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_SIZE] = '\0';
}

int encrypt(char *message, char *key) {
    int i, j;
    char encrypted_message[1000];
    encrypted_message[0] = '\0';

    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            encrypted_message[i] = (message[i] + key[i % KEY_SIZE] - 'a' + 26) % 26 + 'a';
        } else {
            encrypted_message[i] = message[i];
        }
    }

    return strlen(encrypted_message);
}

int decrypt(char *encrypted_message, char *key) {
    int i, j;
    char decrypted_message[1000];
    decrypted_message[0] = '\0';

    for (i = 0; encrypted_message[i]!= '\0'; i++) {
        if (isalpha(encrypted_message[i])) {
            j = (encrypted_message[i] - key[i % KEY_SIZE] + 26) % 26 - 'a' + 'a';
            decrypted_message[i] = j;
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }

    return strlen(decrypted_message);
}

int main() {
    char message[1000];
    char key[KEY_SIZE + 1];
    char encrypted_message[1000];
    char decrypted_message[1000];
    int message_length, encrypted_message_length, decrypted_message_length;

    printf("Enter a message: ");
    fgets(message, 1000, stdin);
    message_length = strlen(message);

    generate_key(key);

    encrypted_message_length = encrypt(message, key);

    printf("Encrypted message: %s\n", encrypted_message);
    printf("Encrypted message length: %d\n", encrypted_message_length);

    decrypted_message_length = decrypt(encrypted_message, key);

    printf("Decrypted message: %s\n", decrypted_message);
    printf("Decrypted message length: %d\n", decrypted_message_length);

    return 0;
}