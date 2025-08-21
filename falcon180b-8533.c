//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    srand(time(0));
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
}

void encrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_index = 0;
    for (int i = 0; i < message_length; i++) {
        char c = message[i];
        if (isalpha(c)) {
            c = toupper(c);
            c = (c - 'A' + key[key_index % KEY_LENGTH]) % 26 + 'A';
            key_index++;
        }
        printf("%c", c);
    }
}

void decrypt(char *ciphertext, char *key) {
    int ciphertext_length = strlen(ciphertext);
    int key_index = 0;
    for (int i = 0; i < ciphertext_length; i++) {
        char c = ciphertext[i];
        if (isalpha(c)) {
            c = toupper(c);
            c = (c - 'A' - key[key_index % KEY_LENGTH] + 26) % 26 + 'A';
            key_index++;
        }
        printf("%c", c);
    }
}

int main() {
    char message[100];
    char key[KEY_LENGTH];
    printf("Enter a message: ");
    fgets(message, 100, stdin);
    generate_key(key);
    printf("Encrypted message: ");
    encrypt(message, key);
    printf("\n");
    printf("Decrypted message: ");
    decrypt(message, key);
    printf("\n");
    return 0;
}