//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_LENGTH 26
#define KEY_LENGTH 10

void generate_key(char* key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = 'a' + rand() % ALPHABET_LENGTH;
    }
    key[KEY_LENGTH] = '\0';
}

int get_char_index(char ch) {
    if (isalpha(ch)) {
        return ch - 'a';
    } else {
        return -1;
    }
}

void encrypt(char* message, char* key, char* encrypted_message) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            encrypted_message[j++] = 'a' + ((get_char_index(message[i]) + get_char_index(key[i % KEY_LENGTH])) % ALPHABET_LENGTH);
        } else {
            encrypted_message[j++] = message[i];
        }
    }
    encrypted_message[j] = '\0';
}

void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    int i, j;
    for (i = 0, j = 0; encrypted_message[i]!= '\0'; i++) {
        if (isalpha(encrypted_message[i])) {
            decrypted_message[j++] = 'a' + ((get_char_index(encrypted_message[i]) - get_char_index(key[i % KEY_LENGTH])) % ALPHABET_LENGTH + 26) % ALPHABET_LENGTH;
        } else {
            decrypted_message[j++] = encrypted_message[i];
        }
    }
    decrypted_message[j] = '\0';
}

int main() {
    char message[1000];
    char key[KEY_LENGTH + 1];
    char encrypted_message[1000];
    char decrypted_message[1000];

    printf("Enter message to encrypt: ");
    fgets(message, sizeof(message), stdin);

    generate_key(key);

    printf("Encrypted message: ");
    encrypt(message, key, encrypted_message);
    printf("%s\n", encrypted_message);

    printf("Decrypted message: ");
    decrypt(encrypted_message, key, decrypted_message);
    printf("%s\n", decrypted_message);

    return 0;
}