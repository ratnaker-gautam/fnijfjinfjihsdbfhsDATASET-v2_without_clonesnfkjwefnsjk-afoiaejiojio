//Falcon-180B DATASET v1.0 Category: Encryption ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define LENGTH 256
#define KEY "futuristic"

int main() {
    char message[LENGTH];
    char encrypted[LENGTH];
    char decrypted[LENGTH];
    int i, j, k;
    char key[LENGTH];

    // get message from user
    printf("Enter message to encrypt: ");
    fgets(message, LENGTH, stdin);

    // remove newline character
    message[strcspn(message, "\n")] = '\0';

    // copy message to encrypted
    for (i = 0; i < strlen(message); i++) {
        encrypted[i] = message[i];
    }

    // encrypt message
    for (i = 0; i < strlen(message); i++) {
        if (isalpha(encrypted[i])) {
            encrypted[i] = (encrypted[i] + (int)KEY[i % strlen(KEY)]) % 26;
        }
    }

    // print encrypted message
    printf("Encrypted message: %s\n", encrypted);

    // get key from user
    printf("Enter decryption key: ");
    fgets(key, LENGTH, stdin);

    // remove newline character
    key[strcspn(key, "\n")] = '\0';

    // copy key to decrypted
    for (i = 0; i < strlen(key); i++) {
        decrypted[i] = key[i];
    }

    // decrypt message
    for (i = 0; i < strlen(message); i++) {
        if (isalpha(encrypted[i])) {
            encrypted[i] = (encrypted[i] - (int)KEY[i % strlen(KEY)] + 26) % 26;
        }
    }

    // copy decrypted to message
    for (i = 0; i < strlen(message); i++) {
        message[i] = encrypted[i];
    }

    // print decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}