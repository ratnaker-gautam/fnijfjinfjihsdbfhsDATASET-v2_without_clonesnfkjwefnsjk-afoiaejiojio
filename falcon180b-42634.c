//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000

void generate_key(char* key, int key_size) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]\:;?><,./-=";
    int charset_size = strlen(charset);

    srand(time(NULL));

    for (int i = 0; i < key_size; i++) {
        key[i] = charset[rand() % charset_size];
    }

    key[key_size] = '\0';
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int plaintext_size = strlen(plaintext);
    int key_size = strlen(key);

    int j = 0;

    for (int i = 0; i < plaintext_size; i++) {
        char ch = plaintext[i];

        if (ch >= 'A' && ch <= 'Z') {
            ciphertext[i] = ch + (key[j] - 'A');
        } else if (ch >= 'a' && ch <= 'z') {
            ciphertext[i] = ch + (key[j] - 'a');
        } else {
            ciphertext[i] = ch;
        }

        j++;
        if (j >= key_size) {
            j = 0;
        }
    }

    ciphertext[plaintext_size] = '\0';
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int ciphertext_size = strlen(ciphertext);
    int key_size = strlen(key);

    int j = 0;

    for (int i = 0; i < ciphertext_size; i++) {
        char ch = ciphertext[i];

        if (ch >= 'A' && ch <= 'Z') {
            plaintext[i] = ch - (key[j] - 'A');
        } else if (ch >= 'a' && ch <= 'z') {
            plaintext[i] = ch - (key[j] - 'a');
        } else {
            plaintext[i] = ch;
        }

        j++;
        if (j >= key_size) {
            j = 0;
        }
    }

    plaintext[ciphertext_size] = '\0';
}

int main() {
    char plaintext[MAX_SIZE];
    char key[MAX_SIZE];
    char ciphertext[MAX_SIZE];

    printf("Enter plaintext: ");
    fgets(plaintext, MAX_SIZE, stdin);

    generate_key(key, strlen(plaintext));

    encrypt(plaintext, key, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}