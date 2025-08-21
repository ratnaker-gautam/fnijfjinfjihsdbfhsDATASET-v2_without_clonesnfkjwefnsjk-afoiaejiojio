//Falcon-180B DATASET v1.0 Category: Encryption ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

typedef struct {
    char *key;
    int key_length;
    int alphabet_length;
    char *alphabet;
} Cipher;

void generate_alphabet(Cipher *cipher) {
    char *alphabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    cipher->alphabet_length = strlen(alphabet);
    cipher->alphabet = malloc(cipher->alphabet_length * sizeof(char));
    memcpy(cipher->alphabet, alphabet, cipher->alphabet_length);
}

void generate_key(Cipher *cipher) {
    cipher->key_length = rand() % 10 + 1;
    cipher->key = malloc(cipher->key_length * sizeof(char));
    for (int i = 0; i < cipher->key_length; i++) {
        char c = rand() % 26 + 'a';
        cipher->key[i] = toupper(c);
    }
}

void encrypt(Cipher *cipher, char *message) {
    int message_length = strlen(message);
    char *ciphertext = malloc(message_length * sizeof(char));
    for (int i = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        int index = 0;
        while (cipher->alphabet[index]!= c) {
            index++;
        }
        char k = cipher->key[i % cipher->key_length];
        int new_index = (index + (k - 'A') % 26) % cipher->alphabet_length;
        ciphertext[i] = cipher->alphabet[new_index];
    }
    printf("Ciphertext: %s\n", ciphertext);
}

int main() {
    Cipher cipher;
    generate_alphabet(&cipher);
    generate_key(&cipher);
    char *message = "Hello, World!";
    encrypt(&cipher, message);
    return 0;
}