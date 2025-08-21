//Falcon-180B DATASET v1.0 Category: Encryption ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to encrypt a string using a key
void encrypt(char* message, char* key) {
    int i, j, k, n = strlen(message);
    char encrypted_message[n];
    memset(encrypted_message, 0, n);

    for (i = 0, j = 0; i < n; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = tolower(message[i]);
            }
            k = message[i] - 'a';
            k = (k + (int)key[j]) % 26;
            if (k < 0) {
                k += 26;
            }
            encrypted_message[i] = k + 'a';
            j = (j + 1) % strlen(key);
        } else {
            encrypted_message[i] = message[i];
        }
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

// Function to decrypt an encrypted string using a key
void decrypt(char* encrypted_message, char* key) {
    int i, j, k, n = strlen(encrypted_message);
    char decrypted_message[n];
    memset(decrypted_message, 0, n);

    for (i = 0, j = 0; i < n; i++) {
        if (isalpha(encrypted_message[i])) {
            k = encrypted_message[i] - 'a';
            k = (k - (int)key[j]) % 26;
            if (k < 0) {
                k += 26;
            }
            decrypted_message[i] = k + 'a';
            j = (j + 1) % strlen(key);
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

// Main function
int main() {
    char message[] = "Hello, world!";
    char key[] = "secretkey";

    encrypt(message, key);
    decrypt(message, key);

    return 0;
}