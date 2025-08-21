//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 16
#define MAX_MESSAGE_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE+1];
    char message[MAX_MESSAGE_SIZE+1];
    char encrypted_message[MAX_MESSAGE_SIZE+1];
    char decrypted_message[MAX_MESSAGE_SIZE+1];
} Cryptography;

void generate_key(Cryptography* cryptography) {
    int i;
    for(i=0; i<MAX_KEY_SIZE; i++) {
        cryptography->key[i] = rand() % 26 + 'a';
    }
    cryptography->key[MAX_KEY_SIZE] = '\0';
}

void encrypt_message(Cryptography* cryptography) {
    int i, j;
    for(i=0, j=0; i<strlen(cryptography->message); i++) {
        if(isalpha(cryptography->message[i])) {
            cryptography->encrypted_message[j++] = cryptography->message[i] + (cryptography->key[i%MAX_KEY_SIZE] - 'a');
        } else {
            cryptography->encrypted_message[j++] = cryptography->message[i];
        }
    }
    cryptography->encrypted_message[j] = '\0';
}

void decrypt_message(Cryptography* cryptography) {
    int i, j;
    for(i=0, j=0; i<strlen(cryptography->encrypted_message); i++) {
        if(isalpha(cryptography->encrypted_message[i])) {
            cryptography->decrypted_message[j++] = cryptography->encrypted_message[i] - (cryptography->key[i%MAX_KEY_SIZE] - 'a');
        } else {
            cryptography->decrypted_message[j++] = cryptography->encrypted_message[i];
        }
    }
    cryptography->decrypted_message[j] = '\0';
}

int main() {
    Cryptography cryptography;
    generate_key(&cryptography);
    printf("Key: %s\n", cryptography.key);
    printf("Enter message to encrypt: ");
    fgets(cryptography.message, MAX_MESSAGE_SIZE, stdin);
    encrypt_message(&cryptography);
    printf("Encrypted message: %s\n", cryptography.encrypted_message);
    decrypt_message(&cryptography);
    printf("Decrypted message: %s\n", cryptography.decrypted_message);
    return 0;
}