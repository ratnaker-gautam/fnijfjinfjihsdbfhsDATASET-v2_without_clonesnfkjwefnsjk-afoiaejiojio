//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 100

typedef struct {
    char name[20];
    int age;
} Person;

void generate_keys(char *public_key, char *private_key) {
    int i;
    for (i = 0; i < SIZE; i++) {
        public_key[i] = rand() % 26 + 'A';
        private_key[i] = rand() % 26 + 'A';
    }
}

void encrypt(char *message, char *public_key, char *encrypted_message) {
    int i;
    for (i = 0; i < strlen(message); i++) {
        encrypted_message[i] = (message[i] + public_key[i % SIZE]) % 26 + 'A';
    }
}

void decrypt(char *encrypted_message, char *private_key, char *decrypted_message) {
    int i;
    for (i = 0; i < strlen(encrypted_message); i++) {
        decrypted_message[i] = (encrypted_message[i] - private_key[i % SIZE] + 26) % 26 + 'A';
    }
}

int main() {
    char public_key[SIZE], private_key[SIZE];
    char message[100], encrypted_message[100], decrypted_message[100];

    generate_keys(public_key, private_key);

    printf("Public Key: %s\n", public_key);
    printf("Private Key: %s\n", private_key);

    strcpy(message, "Hello World!");
    encrypt(message, public_key, encrypted_message);
    printf("Encrypted Message: %s\n", encrypted_message);

    strcpy(decrypted_message, "");
    decrypt(encrypted_message, private_key, decrypted_message);
    printf("Decrypted Message: %s\n", decrypted_message);

    return 0;
}