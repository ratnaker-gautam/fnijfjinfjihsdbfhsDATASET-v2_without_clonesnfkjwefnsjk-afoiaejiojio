//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to encrypt a string using Caesar cipher
void caesar_encrypt(char* str, int shift) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        char c = str[i];
        if (c >= 'a' && c <= 'z') {
            c += shift;
            if (c > 'z') {
                c -= 26;
            }
            str[i] = c;
        } else if (c >= 'A' && c <= 'Z') {
            c += shift;
            if (c > 'Z') {
                c -= 26;
            }
            str[i] = c;
        } else {
            str[i] = c;
        }
    }
}

// Function to decrypt a string using Caesar cipher
void caesar_decrypt(char* str, int shift) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        char c = str[i];
        if (c >= 'a' && c <= 'z') {
            c -= shift;
            if (c < 'a') {
                c += 26;
            }
            str[i] = c;
        } else if (c >= 'A' && c <= 'Z') {
            c -= shift;
            if (c < 'A') {
                c += 26;
            }
            str[i] = c;
        } else {
            str[i] = c;
        }
    }
}

int main() {
    char str[100];
    printf("Enter a string to encrypt: ");
    fgets(str, sizeof(str), stdin);

    // Encrypt the string
    int shift = 3;
    caesar_encrypt(str, shift);

    // Decrypt the encrypted string
    int decrypt_shift = -3;
    caesar_decrypt(str, decrypt_shift);

    printf("Encrypted string: %s\n", str);
    printf("Decrypted string: %s\n", str);

    return 0;
}