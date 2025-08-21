//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 32
#define MAX_KEY_LENGTH 32

// Global variables
char password[MAX_PASSWORD_LENGTH + 1] = { 0 };
char key[MAX_KEY_LENGTH + 1] = { 0 };
char encrypted_password[MAX_PASSWORD_LENGTH + 1] = { 0 };

// Function prototypes
void generate_key(void);
void encrypt_password(void);
void decrypt_password(void);
int main(int argc, char *argv[]) {
    printf("Welcome to the Modern Encryption program!\n");
    printf("Please enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    generate_key();
    encrypt_password();
    printf("Encrypted password: %s\n", encrypted_password);
    decrypt_password();
    printf("Decrypted password: %s\n", encrypted_password);
    return 0;
}

void generate_key(void) {
    int key_length = rand() % MAX_KEY_LENGTH + 1;
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[key_length] = '\0';
}

void encrypt_password(void) {
    int password_length = strlen(password);
    for (int i = 0; i < password_length; i++) {
        if (isalpha(password[i])) {
            int ascii_value = tolower(password[i]) - 'a';
            ascii_value += 13;
            if (ascii_value > 'z') {
                ascii_value -= 26;
            }
            encrypted_password[i] = ascii_value + 'a';
        } else {
            encrypted_password[i] = password[i];
        }
    }
}

void decrypt_password(void) {
    int password_length = strlen(encrypted_password);
    for (int i = 0; i < password_length; i++) {
        if (isalpha(encrypted_password[i])) {
            int ascii_value = tolower(encrypted_password[i]) - 'a';
            ascii_value -= 13;
            if (ascii_value < 'a') {
                ascii_value += 26;
            }
            password[i] = ascii_value + 'a';
        } else {
            password[i] = encrypted_password[i];
        }
    }
}