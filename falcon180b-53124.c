//Falcon-180B DATASET v1.0 Category: Encryption ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 256

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    int key_length;
    int message_length;
    int i, j;

    // Generate random key
    srand(time(NULL));
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }

    // Get message from user
    printf("Enter message to encrypt: ");
    scanf("%s", message);
    message_length = strlen(message);

    // Get key length from user
    printf("Enter key length (1-%d): ", MAX_KEY_LENGTH);
    scanf("%d", &key_length);

    // Encrypt message
    for (i = 0; i < message_length; i++) {
        message[i] = toupper(message[i]);
    }
    for (i = 0; i < key_length; i++) {
        for (j = 0; j < 26; j++) {
            if (key[i] == 'A' + j) {
                key[i] = 'A';
            } else {
                key[i] = 'A' + (j + 1);
            }
        }
    }
    for (i = 0; i < message_length; i++) {
        if (message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = 'A' + (message[i] - 'A' + key[i % key_length] - 'A') % 26;
        } else {
            message[i] = message[i];
        }
    }

    // Print encrypted message
    printf("Encrypted message: %s\n", message);

    return 0;
}