//Falcon-180B DATASET v1.0 Category: Encryption ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 32
#define MAX_ENCRYPTED_STRING_SIZE 1024

void generate_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_SIZE - 1] = '\0';
}

int main() {
    char key[MAX_KEY_SIZE];
    generate_key(key);
    printf("Encryption key: %s\n", key);

    char plaintext[MAX_ENCRYPTED_STRING_SIZE];
    printf("Enter plaintext: ");
    fgets(plaintext, MAX_ENCRYPTED_STRING_SIZE, stdin);

    int plaintext_length = strlen(plaintext);
    char encrypted_text[plaintext_length + 1];
    encrypted_text[plaintext_length] = '\0';

    int j = 0;
    for (int i = 0; i < plaintext_length; i++) {
        if (isalpha(plaintext[i])) {
            encrypted_text[j] = (char) ((int) plaintext[i] + (int) key[i % MAX_KEY_SIZE] - 97);
            j++;
        } else {
            encrypted_text[j] = plaintext[i];
            j++;
        }
    }

    printf("Encrypted text: %s\n", encrypted_text);

    char decrypted_text[MAX_ENCRYPTED_STRING_SIZE];
    int k = 0;
    for (int i = 0; i < plaintext_length; i++) {
        if (isalpha(plaintext[i])) {
            decrypted_text[k] = (char) ((int) encrypted_text[i] - (int) key[i % MAX_KEY_SIZE] + 97);
            k++;
        } else {
            decrypted_text[k] = encrypted_text[i];
            k++;
        }
    }

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}