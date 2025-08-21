//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define KEY_SIZE 32
#define DATA_SIZE 256
#define VERSION "CyberCrypt v1.0"

void generateKey(char *key) {
    for(int i = 0; i < KEY_SIZE - 1; i++) {
        key[i] = 'A' + (rand() % 26);
    }
    key[KEY_SIZE - 1] = '\0';
}

void encrypt(char *data, char *key, char *encrypted) {
    for(int i = 0; i < strlen(data); i++) {
        encrypted[i] = data[i] ^ key[i % (KEY_SIZE - 1)];
    }
    encrypted[strlen(data)] = '\0';
}

void decrypt(char *encrypted, char *key, char *decrypted) {
    for(int i = 0; i < strlen(encrypted); i++) {
        decrypted[i] = encrypted[i] ^ key[i % (KEY_SIZE - 1)];
    }
    decrypted[strlen(encrypted)] = '\0';
}

void printHeader() {
    printf("====================================\n");
    printf("%s\n", VERSION);
    printf("====================================\n");
}

void visualizeEncryption(const char *data, const char *encrypted) {
    printf("\n--- Encryption Visualization ---\n");
    printf("Original Data:   %s\n", data);
    printf("Encrypted Data:  ");
    for(int i = 0; i < strlen(encrypted); i++) {
        printf("0x%02X ", (unsigned char) encrypted[i]);
    }
    printf("\n-------------------------------\n");
}

void visualizeDecryption(const char *encrypted, const char *decrypted) {
    printf("\n--- Decryption Visualization ---\n");
    printf("Encrypted Data:  ");
    for(int i = 0; i < strlen(encrypted); i++) {
        printf("0x%02X ", (unsigned char) encrypted[i]);
    }
    printf("\nDecrypted Data:   %s\n", decrypted);
    printf("-------------------------------\n");
}

int main() {
    char key[KEY_SIZE];
    char data[DATA_SIZE];
    char encrypted[DATA_SIZE];
    char decrypted[DATA_SIZE];

    // Basic setup
    srand(time(NULL));
    printHeader();

    printf("Enter data to be encrypted (max %d characters): ", DATA_SIZE - 1);
    fgets(data, DATA_SIZE, stdin);
    data[strcspn(data, "\n")] = 0; // Remove trailing newline

    generateKey(key);
    encrypt(data, key, encrypted);
    visualizeEncryption(data, encrypted);
    
    decrypt(encrypted, key, decrypted);
    visualizeDecryption(encrypted, decrypted);

    printf("\nKey Used:  ");
    for(int i = 0; i < KEY_SIZE - 1; i++) {
        printf("0x%02X ", (unsigned char) key[i]);
    }
    printf("\n");

    return 0;
}