//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

void generate_key(char* key) {
    int i;
    for(i=0; i<MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[MAX_KEY_LENGTH] = '\0';
}

void encrypt(char* message, char* key) {
    int i, j;
    for(i=0, j=0; i<strlen(message); i++) {
        if(isalpha(message[i])) {
            message[i] = toupper(message[i]);
            if(isalpha(key[j])) {
                message[i] = (message[i] - 'A' + key[j] - 'A') % 26 + 'A';
            }
            j = (j + 1) % MAX_KEY_LENGTH;
        }
    }
}

void decrypt(char* message, char* key) {
    int i, j;
    for(i=0, j=0; i<strlen(message); i++) {
        if(isalpha(message[i])) {
            message[i] = toupper(message[i]);
            if(isalpha(key[j])) {
                message[i] = (message[i] - 'A' + 'A' - key[j]) % 26 + 'A';
            }
            j = (j + 1) % MAX_KEY_LENGTH;
        }
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH], key[MAX_KEY_LENGTH];
    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    generate_key(key);
    encrypt(message, key);
    printf("Encrypted message: %s\n", message);
    decrypt(message, key);
    printf("Decrypted message: %s\n", message);
    return 0;
}