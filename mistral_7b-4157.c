//MISTRAL-7B DATASET v1.0 Category: Cryptography Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define KEY_SIZE 26
#define MESSAGE_SIZE 100
#define ALPHABET_SIZE 26
#define FILE_NAME "message.txt"

char key[KEY_SIZE];
char encrypted_message[MESSAGE_SIZE];
char decrypted_message[MESSAGE_SIZE];

void generate_key() {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = 'A' + (rand() % ALPHABET_SIZE);
    }
}

void encrypt(char message[], char key[]) {
    int i, j;
    for (i = 0; message[i] != '\0'; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            if (message[i] == key[j]) {
                encrypted_message[i] = key[(j + 1) % KEY_SIZE];
                break;
            }
        }
        encrypted_message[i] = message[i];
    }
}

void decrypt(char encrypted_message[], char key[]) {
    int i, j;
    for (i = 0; encrypted_message[i] != '\0'; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            if (encrypted_message[i] == key[j]) {
                decrypted_message[i] = key[(j - 1 + KEY_SIZE) % KEY_SIZE];
                break;
            }
        }
        decrypted_message[i] = encrypted_message[i];
    }
}

int main() {
    srand(time(NULL));
    generate_key();

    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    char message[MESSAGE_SIZE];
    fgets(message, MESSAGE_SIZE, fp);

    fclose(fp);

    encrypt(message, key);

    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(encrypted_message, key);

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}