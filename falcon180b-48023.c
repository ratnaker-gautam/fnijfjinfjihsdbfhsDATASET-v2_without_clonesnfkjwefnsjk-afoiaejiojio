//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_LENGTH] = '\0';
}

void encrypt(char *message, char *key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (message[i] - 'A' + key[j] - 'a') % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' + key[j] - 'a') % 26 + 'a';
            }
            j++;
            if (j == KEY_LENGTH) {
                j = 0;
            }
        }
    }
}

void decrypt(char *message, char *key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (message[i] - 'A' - key[j] + 26) % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' - key[j] + 26) % 26 + 'a';
            }
            j++;
            if (j == KEY_LENGTH) {
                j = 0;
            }
        }
    }
}

void print_message(char *message) {
    int i;
    for (i = 0; message[i]!= '\0'; i++) {
        if (isprint(message[i])) {
            printf("%c", message[i]);
        } else {
            printf(".");
        }
    }
    printf("\n");
}

int main(void) {
    srand(time(NULL));
    char message[1024];
    char key[KEY_LENGTH + 1];

    printf("Enter a message to encrypt: ");
    fgets(message, sizeof(message), stdin);

    generate_key(key);

    encrypt(message, key);
    printf("Encrypted message: ");
    print_message(message);

    decrypt(message, key);
    printf("Decrypted message: ");
    print_message(message);

    return 0;
}