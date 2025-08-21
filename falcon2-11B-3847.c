//Falcon2-11B DATASET v1.0 Category: Encryption ; Style: high level of detail
#include <stdio.h>
#include <string.h>

// Function to encrypt a string
void encrypt(char *str) {
    int length = strlen(str);
    char encrypted[length + 1];

    // Encrypt each character
    for (int i = 0; i < length; i++) {
        encrypted[i] = str[i] + 2;
        if (encrypted[i] > 'z') {
            encrypted[i] = 'a' - 26;
        }
    }

    // Add a null character at the end of the encrypted string
    encrypted[length] = '\0';

    // Print the encrypted string
    printf("Encrypted string: %s\n", encrypted);
}

// Function to decrypt a string
void decrypt(char *str) {
    int length = strlen(str);
    char decrypted[length + 1];

    // Decrypt each character
    for (int i = 0; i < length; i++) {
        decrypted[i] = str[i] - 2;
        if (decrypted[i] < 'a') {
            decrypted[i] = 'z' + 26 - decrypted[i];
        }
    }

    // Add a null character at the end of the decrypted string
    decrypted[length] = '\0';

    // Print the decrypted string
    printf("Decrypted string: %s\n", decrypted);
}

int main() {
    char str[] = "Hello, world!";
    encrypt(str);
    decrypt(str);

    return 0;
}