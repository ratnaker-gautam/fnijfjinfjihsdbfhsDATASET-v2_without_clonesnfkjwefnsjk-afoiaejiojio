//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TEXT_LENGTH 1024
#define KEY_LENGTH 16

void generateKey(char *key, int length) {
    static const char alphanum[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < length; i++) {
        key[i] = alphanum[rand() % (sizeof(alphanum) - 1)];
    }
    key[length] = '\0';
}

void encrypt(const char *text, const char *key, char *encryptedText) {
    for (int i = 0; i < strlen(text); i++) {
        encryptedText[i] = text[i] ^ key[i % KEY_LENGTH];
    }
    encryptedText[strlen(text)] = '\0'; // Null-terminate the encrypted string
}

void decrypt(const char *encryptedText, const char *key, char *decryptedText) {
    for (int i = 0; i < strlen(encryptedText); i++) {
        decryptedText[i] = encryptedText[i] ^ key[i % KEY_LENGTH];
    }
    decryptedText[strlen(encryptedText)] = '\0'; // Null-terminate the decrypted string
}

void printStatistics(const char *text, const char *encryptedText, const char *decryptedText) {
    printf("\nStatistics:\n");
    printf("Original Text Length: %lu\n", strlen(text));
    printf("Encrypted Text Length: %lu\n", strlen(encryptedText));
    printf("Decrypted Text Length: %lu\n", strlen(decryptedText));

    int originalCharCount[256] = {0};
    int encryptedCharCount[256] = {0};
    int decryptedCharCount[256] = {0};

    // Counting characters in original text
    for (int i = 0; i < strlen(text); i++) {
        originalCharCount[(unsigned char)text[i]]++;
    }

    // Counting characters in encrypted text
    for (int i = 0; i < strlen(encryptedText); i++) {
        encryptedCharCount[(unsigned char)encryptedText[i]]++;
    }

    // Counting characters in decrypted text
    for (int i = 0; i < strlen(decryptedText); i++) {
        decryptedCharCount[(unsigned char)decryptedText[i]]++;
    }

    printf("\nCharacter Frequency in Original Text:\n");
    for (int i = 0; i < 256; i++) {
        if (originalCharCount[i] > 0) {
            printf("Character '%c': %d\n", (char)i, originalCharCount[i]);
        }
    }

    printf("\nCharacter Frequency in Encrypted Text:\n");
    for (int i = 0; i < 256; i++) {
        if (encryptedCharCount[i] > 0) {
            printf("Character '%c': %d\n", (char)i, encryptedCharCount[i]);
        }
    }

    printf("\nCharacter Frequency in Decrypted Text:\n");
    for (int i = 0; i < 256; i++) {
        if (decryptedCharCount[i] > 0) {
            printf("Character '%c': %d\n", (char)i, decryptedCharCount[i]);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char text[MAX_TEXT_LENGTH];
    char key[KEY_LENGTH + 1]; // +1 for the null terminator
    char encryptedText[MAX_TEXT_LENGTH];
    char decryptedText[MAX_TEXT_LENGTH];

    printf("Enter text to encrypt (max %d characters): ", MAX_TEXT_LENGTH - 1);
    fgets(text, MAX_TEXT_LENGTH, stdin);
    text[strcspn(text, "\n")] = 0; // Remove trailing newline

    generateKey(key, KEY_LENGTH);
    printf("\nGenerated Key: %s\n", key);

    encrypt(text, key, encryptedText);
    printf("\nEncrypted Text: %s\n", encryptedText);

    decrypt(encryptedText, key, decryptedText);
    printf("\nDecrypted Text: %s\n", decryptedText);

    printStatistics(text, encryptedText, decryptedText);

    return 0;
}