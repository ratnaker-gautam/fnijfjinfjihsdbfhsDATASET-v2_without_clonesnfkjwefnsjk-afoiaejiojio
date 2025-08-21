//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 25
#define MAX_PLAINTEXT_SIZE 100
#define ALPHABET_SIZE 26

char key[KEY_SIZE];
char encrypted_text[MAX_PLAINTEXT_SIZE];
char decrypted_text[MAX_PLAINTEXT_SIZE];

void generate_key() {
    int i;
    srand(time(NULL));
    for(i = 0; i < KEY_SIZE; i++) {
        key[i] = 'A' + (rand() % ALPHABET_SIZE);
    }
}

void encrypt(char *plaintext) {
    int i, j;
    for(i = 0; plaintext[i] != '\0'; i++) {
        for(j = 0; key[j] != '\0'; j++) {
            if(plaintext[i] == key[j]) {
                encrypted_text[i] = key[(j + 1) % KEY_SIZE];
                break;
            }
        }
        encrypted_text[i] = plaintext[i];
    }
}

void decrypt(char *encrypted) {
    int i, j;
    for(i = 0; encrypted[i] != '\0'; i++) {
        for(j = 0; key[j] != '\0'; j++) {
            if(encrypted[i] == key[j]) {
                decrypted_text[i] = key[(j - 1 + KEY_SIZE) % KEY_SIZE];
                break;
            }
        }
        decrypted_text[i] = encrypted[i];
    }
}

int main() {
    char plaintext[MAX_PLAINTEXT_SIZE];
    int len;

    generate_key();

    printf("Enter the plaintext: ");
    scanf("%s", plaintext);

    len = strlen(plaintext);
    encrypt(plaintext);

    printf("Encrypted text: %s\n", encrypted_text);

    decrypt(encrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}