//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 50
#define MAX_KEY_LENGTH 20

void encryption(char *message, char *key);
void decryption(char *encrypted_message, char *key);

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];

    printf("Enter your message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    printf("Enter your key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    encryption(message, key);
    printf("Encrypted message: ");
    printf("%s\n", encrypted_message);

    decryption(encrypted_message, key);
    printf("Decrypted message: ");
    printf("%s\n", message);

    return 0;
}

void encryption(char *message, char *key) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(message); i++) {
        temp = message[i];
        for (j = 0; j < strlen(key); j++) {
            if (temp ^ key[j]) {
                temp = (temp + key[j]) % 2;
            }
        }
        message[i] = temp;
    }
}

void decryption(char *encrypted_message, char *key) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(encrypted_message); i++) {
        temp = encrypted_message[i];
        for (j = 0; j < strlen(key); j++) {
            if (temp ^ key[j]) {
                temp = (temp - key[j]) % 2;
            }
        }
        encrypted_message[i] = temp;
    }
}