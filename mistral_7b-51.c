//MISTRAL-7B DATASET v1.0 Category: Modern Encryption ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define KEY_LENGTH 26
#define BUFFER_SIZE 100

void print_menu();
int get_key();
void encrypt(char *plaintext, char *ciphertext, int key);
void decrypt(char *ciphertext, char *plaintext, int key);
int main() {
    char plaintext[BUFFER_SIZE];
    char ciphertext[BUFFER_SIZE];
    int key;

    srand(time(NULL));

    print_menu();

    fgets(plaintext, BUFFER_SIZE, stdin);
    plaintext[strcspn(plaintext, "\n")] = '\0';

    key = get_key();

    encrypt(plaintext, ciphertext, key);

    printf("Encrypted Text: %s\n", ciphertext);

    decrypt(ciphertext, plaintext, key);

    printf("Decrypted Text: %s\n", plaintext);

    return 0;
}

void print_menu() {
    printf("\n----------------------------------\n");
    printf("| Modern Encryption Program        |\n");
    printf("|----------------------------------|\n");
    printf("| Press 1 to Encrypt              |\n");
    printf("| Press 2 to Decrypt              |\n");
    printf("| Press 3 to Exit                 |\n");
    printf("|----------------------------------|\n");
}

int get_key() {
    int random_number;

    do {
        random_number = rand() % KEY_LENGTH;
    } while (random_number == 0);

    return random_number;
}

void encrypt(char *plaintext, char *ciphertext, int key) {
    int i;

    for (i = 0; plaintext[i] != '\0'; i++) {
        if (isalpha(plaintext[i])) {
            if (islower(plaintext[i])) {
                ciphertext[i] = ((plaintext[i] + key - 'a') % 26) + 'a';
            } else {
                ciphertext[i] = ((plaintext[i] + key - 'A') % 26) + 'A';
            }
        } else {
            ciphertext[i] = plaintext[i];
        }
    }

    ciphertext[i] = '\0';
}

void decrypt(char *ciphertext, char *plaintext, int key) {
    int i;

    for (i = 0; ciphertext[i] != '\0'; i++) {
        if (isalpha(ciphertext[i])) {
            if (islower(ciphertext[i])) {
                plaintext[i] = ((ciphertext[i] - key + 26) % 26) + 'a';
            } else {
                plaintext[i] = ((ciphertext[i] - key + 26) % 26) + 'A';
            }
        } else {
            plaintext[i] = ciphertext[i];
        }
    }

    plaintext[i] = '\0';
}