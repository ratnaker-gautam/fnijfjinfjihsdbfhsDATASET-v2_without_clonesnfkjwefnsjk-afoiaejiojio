//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = 'a' + rand() % 26;
    }
    key[KEY_LENGTH] = '\0';
}

void encrypt(char *message, char *key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++, j++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            message[i] = 'a' + (message[i] - 'a' + key[j % KEY_LENGTH] - 'a') % 26;
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = 'A' + (message[i] - 'A' + key[j % KEY_LENGTH] - 'A') % 26;
        }
    }
}

void decrypt(char *message, char *key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++, j++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            message[i] = 'a' + (message[i] - 'a' - key[j % KEY_LENGTH] + 26) % 26;
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = 'A' + (message[i] - 'A' - key[j % KEY_LENGTH] + 26) % 26;
        }
    }
}

int main() {
    srand(time(NULL));
    char message[100];
    char key[KEY_LENGTH + 1];

    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);

    generate_key(key);

    printf("Encrypted message: %s\n", message);
    encrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}