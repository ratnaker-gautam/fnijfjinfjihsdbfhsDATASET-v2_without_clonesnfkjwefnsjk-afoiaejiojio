//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 26
#define MAX_SIZE 100
#define KEY_SIZE 10

char alphabet[] = "abcdefghijklmnopqrstuvwxyz";
char reverse_alphabet[SIZE];
char message[MAX_SIZE];
char key[KEY_SIZE];
char encrypted_message[MAX_SIZE];
char decrypted_message[MAX_SIZE];

void generate_reverse_alphabet() {
    int i;
    for (i = 0; i < SIZE; i++) {
        reverse_alphabet[i] = alphabet[SIZE - 1 - i];
    }
}

void generate_key() {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = alphabet[rand() % SIZE];
    }
}

void encrypt_message() {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i]) && islower(message[i])) {
            encrypted_message[j++] = reverse_alphabet[(int)message[i] - 97];
        } else {
            encrypted_message[j++] = message[i];
        }
    }
    encrypted_message[j] = '\0';
}

void decrypt_message() {
    int i, j;
    for (i = 0, j = 0; i < strlen(encrypted_message); i++) {
        if (isalpha(encrypted_message[i]) && islower(encrypted_message[i])) {
            decrypted_message[j++] = alphabet[(int)encrypted_message[i] - 97];
        } else {
            decrypted_message[j++] = encrypted_message[i];
        }
    }
    decrypted_message[j] = '\0';
}

int main() {
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_SIZE, stdin);
    printf("Enter a key: ");
    fgets(key, KEY_SIZE, stdin);

    generate_reverse_alphabet();
    generate_key();

    encrypt_message();
    printf("Encrypted message: %s\n", encrypted_message);

    decrypt_message();
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}