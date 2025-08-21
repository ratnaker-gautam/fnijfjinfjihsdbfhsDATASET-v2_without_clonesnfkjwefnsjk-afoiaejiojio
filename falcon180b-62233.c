//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 32

void generate_key(char *key, int length) {
    int i;
    for (i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[length] = '\0';
}

void encrypt(char *message, char *key) {
    int i, j;
    for (i = 0, j = 0; message[i]; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = 'A' + (message[i] - 'A' + key[j] - 'A') % 26;
            } else {
                message[i] = 'a' + (message[i] - 'a' + key[j] - 'A') % 26;
            }
            j = (j + 1) % strlen(key);
        } else {
            message[i] = message[i];
        }
    }
}

void decrypt(char *message, char *key) {
    int i, j;
    for (i = 0, j = 0; message[i]; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = 'A' + (message[i] - 'A' - key[j] + 26) % 26;
            } else {
                message[i] = 'a' + (message[i] - 'a' - key[j] + 26) % 26;
            }
            j = (j + 1) % strlen(key);
        } else {
            message[i] = message[i];
        }
    }
}

int main() {
    srand(time(NULL));
    char message[1000];
    printf("Enter message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    char key[MAX_KEY_LENGTH];
    generate_key(key, rand() % MAX_KEY_LENGTH + 1);
    encrypt(message, key);
    printf("Encrypted message: %s\n", message);
    decrypt(message, key);
    printf("Decrypted message: %s\n", message);
    return 0;
}