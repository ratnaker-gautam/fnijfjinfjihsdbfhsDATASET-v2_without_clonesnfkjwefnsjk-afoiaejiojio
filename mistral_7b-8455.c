//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: cheerful
#include <stdio.h>
#include <string.h>

// Define the key array with cheerful animals
char key[] = "TIGERLEMONTAXELEPHANTZebra";

// Function to shift characters by a given amount
int shift_char(char c, int shift) {
    if (isalpha(c)) {
        if (isupper(c))
            return (char)(((int)c + shift - 65) % 26 + 65);
        else
            return (char)(((int)c + shift - 97) % 26 + 97);
    } else {
        return c;
    }
}

// Function to encrypt a given text using the key
void encrypt(char *text) {
    int key_index = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalnum(text[i])) {
            if (isalpha(text[i])) {
                text[i] = shift_char(text[i], key_index % 26);
            } else {
                text[i] = text[i]; // Numbers remain unchanged
            }
            key_index++;
            if (key_index >= strlen(key)) {
                key_index = 0;
            }
        }
    }
}

int main() {
    char input[100];
    printf("Enter the text to encrypt: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    // Remove spaces to simplify encryption
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] == ' ') {
            for (int j = i; input[j] != '\0'; j++) {
                input[j] = input[j + 1];
            }
            i--;
        }
    }

    printf("Key: %s\n", key);

    encrypt(input);

    printf("Encrypted text: %s\n", input);

    return 0;
}