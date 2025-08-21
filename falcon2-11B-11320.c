//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define KEY 0x41

int main() {
    char message[100];
    char encrypted[100];
    char decrypted[100];
    bool player1, player2;

    printf("Player 1: ");
    fgets(message, sizeof(message), stdin);

    printf("Player 2: ");
    fgets(message, sizeof(message), stdin);

    player1 = strcmp(message, "true") == 0;
    player2 = strcmp(message, "true") == 0;

    if (player1) {
        for (int i = 0; i < strlen(message); i++) {
            encrypted[i] = message[i] ^ KEY;
        }
    }

    if (player2) {
        for (int i = 0; i < strlen(message); i++) {
            encrypted[i] = message[i] ^ KEY;
        }
    }

    printf("Encrypted message: %s\n", encrypted);

    if (player1) {
        for (int i = 0; i < strlen(encrypted); i++) {
            decrypted[i] = encrypted[i] ^ KEY;
        }
    }

    if (player2) {
        for (int i = 0; i < strlen(encrypted); i++) {
            decrypted[i] = encrypted[i] ^ KEY;
        }
    }

    printf("Decrypted message: %s\n", decrypted);

    return 0;
}