//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to encrypt the text using Caesar cipher
void caesarCipher(char *text, int shift) {
    int i, len = strlen(text);
    char c;

    // Iterate through each character of the text
    for (i = 0; i < len; i++) {
        c = text[i];

        // If the character is an uppercase letter, encrypt it
        if (c >= 'A' && c <= 'Z') {
            c += shift;
            if (c > 'Z')
                c -= 26; // Wrap around to the beginning of the alphabet
            text[i] = c;
        }
        // If the character is a lowercase letter, encrypt it
        else if (c >= 'a' && c <= 'z') {
            c += shift;
            if (c > 'z')
                c -= 26; // Wrap around to the beginning of the alphabet
            text[i] = c;
        }
    }
}

// Function to decrypt the text using Caesar cipher
void caesarCipherDecrypt(char *text, int shift) {
    int i, len = strlen(text);
    char c;

    // Iterate through each character of the text
    for (i = 0; i < len; i++) {
        c = text[i];

        // If the character is an uppercase letter, decrypt it
        if (c >= 'A' && c <= 'Z') {
            c -= shift;
            if (c < 'A')
                c += 26; // Wrap around to the end of the alphabet
            text[i] = c;
        }
        // If the character is a lowercase letter, decrypt it
        else if (c >= 'a' && c <= 'z') {
            c -= shift;
            if (c < 'a')
                c += 26; // Wrap around to the end of the alphabet
            text[i] = c;
        }
    }
}

int main() {
    char text[100];
    int shift = 3;

    // Prompt the user for the text to encrypt
    printf("Enter the text to encrypt: ");
    fgets(text, sizeof(text), stdin);

    // Encrypt the text using Caesar cipher
    caesarCipher(text, shift);

    // Print the encrypted text
    printf("Encrypted text: %s\n", text);

    // Prompt the user for the text to decrypt
    printf("Enter the text to decrypt: ");
    fgets(text, sizeof(text), stdin);

    // Decrypt the text using Caesar cipher
    caesarCipherDecrypt(text, shift);

    // Print the decrypted text
    printf("Decrypted text: %s\n", text);

    return 0;
}