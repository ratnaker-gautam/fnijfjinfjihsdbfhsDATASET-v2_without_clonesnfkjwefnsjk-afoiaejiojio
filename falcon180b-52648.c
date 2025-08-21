//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LENGTH 1000000
#define KEY_LENGTH 16

typedef struct {
    char key[KEY_LENGTH];
    int index;
} vigenere_t;

void generate_key(char *key, int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[length] = '\0';
}

void vigenere_encrypt(char *plaintext, vigenere_t *vigenere, char *ciphertext) {
    int plaintext_length = strlen(plaintext);
    int ciphertext_length = strlen(ciphertext);

    for (int i = 0; i < plaintext_length; i++) {
        if (isalpha(plaintext[i])) {
            int key_index = (int) plaintext[i] - 65;
            ciphertext[i] = (vigenere->key[key_index % KEY_LENGTH] + plaintext[i]) % 26 + 65;
        } else {
            ciphertext[i] = plaintext[i];
        }
    }
}

int main() {
    char plaintext[LENGTH];
    char ciphertext[LENGTH];
    vigenere_t vigenere;

    printf("Enter plaintext: ");
    fgets(plaintext, LENGTH, stdin);

    generate_key(vigenere.key, KEY_LENGTH);

    vigenere_encrypt(plaintext, &vigenere, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    return 0;
}