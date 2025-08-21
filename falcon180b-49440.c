//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000
#define MAX_KEY_LENGTH 100

void encrypt(char* message, char* key, char* result) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    if (message_length == 0 || key_length == 0) {
        strcpy(result, "");
        return;
    }

    if (message_length > MAX_LENGTH || key_length > MAX_KEY_LENGTH) {
        strcpy(result, "Error: Message or key too long");
        return;
    }

    int i, j, k;
    char key_index = 0;

    for (i = 0; i < message_length; i++) {
        result[i] = message[i];
    }

    for (i = 0; i < message_length; i++) {
        if (isalpha(result[i])) {
            result[i] = result[i] + key_index;
        }

        if (result[i] > 'z') {
            result[i] = result[i] - 26;
        } else if (result[i] < 'a') {
            result[i] = result[i] + 26;
        }

        key_index = (key_index + 1) % key_length;
    }
}

int main() {
    char message[MAX_LENGTH];
    char key[MAX_KEY_LENGTH];
    char result[MAX_LENGTH];

    printf("Enter message to encrypt: ");
    fgets(message, MAX_LENGTH, stdin);

    printf("Enter key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    encrypt(message, key, result);

    printf("Encrypted message: %s\n", result);

    return 0;
}