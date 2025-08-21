//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100 // Maximum length of encryption key
#define MAX_TEXT_LENGTH 1000 // Maximum length of text to be encrypted

// Function to encrypt the given text using the provided key
void encrypt(char* text, char* key) {
    int text_length = strlen(text);
    int key_length = strlen(key);

    // Check if key is valid
    if (key_length <= 0 || key_length > MAX_KEY_LENGTH) {
        printf("Invalid encryption key.\n");
        return;
    }

    // Create the encryption table
    int table[26] = {0};
    for (int i = 0; i < key_length; i++) {
        table[(int)key[i] - 97] = i;
    }

    // Encrypt the text
    char encrypted_text[MAX_TEXT_LENGTH] = "";
    for (int i = 0; i < text_length; i++) {
        if (text[i] >= 97 && text[i] <= 122) {
            int index = (int)text[i] - 97;
            if (table[index]!= 0) {
                encrypted_text[i] = (char)table[index] + 97;
            } else {
                encrypted_text[i] = text[i];
            }
        } else {
            encrypted_text[i] = text[i];
        }
    }

    // Print the encrypted text
    printf("Encrypted text: %s\n", encrypted_text);
}

int main() {
    char text[MAX_TEXT_LENGTH] = "The quick brown fox jumps over the lazy dog. ";
    char key[MAX_KEY_LENGTH] = "sherlock";

    encrypt(text, key);

    return 0;
}