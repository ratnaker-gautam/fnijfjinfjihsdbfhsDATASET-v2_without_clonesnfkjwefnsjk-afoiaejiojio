//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>

#define KEY_SIZE 26

char key[KEY_SIZE];

void encrypt(char* message, char* cipher) {
    int i, j, k;
    int length = strlen(message);
    for (i = 0; i < length; i++) {
        k = i % KEY_SIZE;
        j = message[i] - 'A';
        cipher[i] = ((j + key[k]) % 26) + 'A';
    }
}

void decrypt(char* cipher, char* message) {
    int i, j, k;
    int length = strlen(cipher);
    for (i = 0; i < length; i++) {
        k = i % KEY_SIZE;
        j = cipher[i] - 'A';
        message[i] = ((j - key[k]) % 26) + 'A';
    }
}

int main() {
    char message[100];
    char cipher[100];
    char decrypted[100];
    
    printf("Enter a message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    
    printf("Enter a key: ");
    fgets(key, sizeof(key), stdin);
    
    encrypt(message, cipher);
    
    printf("Cipher text: %s\n", cipher);
    
    printf("Enter a cipher text to decrypt: ");
    fgets(cipher, sizeof(cipher), stdin);
    
    decrypt(cipher, decrypted);
    
    printf("Decrypted message: %s\n", decrypted);
    
    return 0;
}