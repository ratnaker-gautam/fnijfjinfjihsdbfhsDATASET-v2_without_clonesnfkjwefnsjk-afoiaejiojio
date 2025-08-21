//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000
#define KEY_SIZE 16

int main() {
    char message[SIZE];
    char key[KEY_SIZE];
    char encrypted[SIZE];
    char decrypted[SIZE];

    // Generate key
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }

    // Get message from user
    printf("Enter message: ");
    fgets(message, SIZE, stdin);

    // Encrypt message
    for (int i = 0; i < strlen(message); i++) {
        encrypted[i] = ((message[i] - 'A') + (key[i % KEY_SIZE] - 'A')) % 26 + 'A';
    }

    // Display encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < strlen(encrypted); i++) {
        printf("%c", encrypted[i]);
    }
    printf("\n");

    // Decrypt message
    for (int i = 0; i < strlen(encrypted); i++) {
        decrypted[i] = ((encrypted[i] - 'A') - (key[i % KEY_SIZE] - 'A')) % 26 + 'A';
    }

    // Display decrypted message
    printf("Decrypted message: ");
    for (int i = 0; i < strlen(decrypted); i++) {
        printf("%c", decrypted[i]);
    }
    printf("\n");

    return 0;
}