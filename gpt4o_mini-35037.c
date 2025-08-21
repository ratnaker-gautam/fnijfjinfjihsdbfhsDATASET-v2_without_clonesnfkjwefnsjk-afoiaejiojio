//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: irregular
#include <stdio.h>
#include <string.h>

void encrypt(char *plaintext, int key) {
    char ch; // Character to hold each character of the plaintext
    for (int i = 0; plaintext[i] != '\0'; ++i) {  // Loop through each char
        ch = plaintext[i];
        // Shift uppercase letters
        if (ch >= 'A' && ch <= 'Z') {
            ch = (ch - 'A' + key) % 26 + 'A';
        }
        // Shift lowercase letters
        else if (ch >= 'a' && ch <= 'z') {
            ch = (ch - 'a' + key) % 26 + 'a';
        }
        plaintext[i] = ch; // Update the character
    }
}

void decrypt(char *ciphertext, int key) {
    char ch; // Character to hold each character of the ciphertext
    for (int i = 0; ciphertext[i] != '\0'; ++i) {  // Loop through each char
        ch = ciphertext[i];
        // Shift uppercase letters
        if (ch >= 'A' && ch <= 'Z') {
            ch = (ch - 'A' - key + 26) % 26 + 'A'; // Added 26 to avoid negative
        }
        // Shift lowercase letters
        else if (ch >= 'a' && ch <= 'z') {
            ch = (ch - 'a' - key + 26) % 26 + 'a'; // Same reasoning as above
        }
        ciphertext[i] = ch; // Update the character
    }
}

int main() {
    int shift = 4; // Shift value for Caesar cipher (can be any int)
    char text[100]; // Buffer for user input text 
    // User input prompt
    printf("Enter your text for encryption:\n");
    fgets(text, sizeof(text), stdin); // Read user input from stdin

    // Encryption Step
    printf("Original Text: %s", text); 
    encrypt(text, shift); // Encrypt the text
    printf("Encrypted Text: %s\n", text); // Show the encrypted text

    // Decryption Step
    decrypt(text, shift); // Decrypt the text
    printf("Decrypted Text: %s\n", text); // Show the decrypted text

    return 0; // Exit the program
}