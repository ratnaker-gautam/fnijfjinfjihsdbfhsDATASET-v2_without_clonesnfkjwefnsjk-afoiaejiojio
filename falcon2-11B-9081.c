//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// Function to encrypt the message
void encrypt(char *msg, char *key)
{
    int i, j, k, l, m, n, p, q, r;
    int len = strlen(msg);
    int keyLen = strlen(key);

    // Initialize the encrypted message
    char *encryptedMsg = (char *) malloc(len * sizeof(char));

    // Convert the message to lowercase
    for (i = 0; i < len; i++) {
        encryptedMsg[i] = tolower(msg[i]);
    }

    // Encrypt the message
    for (i = 0; i < len; i++) {
        for (j = 0; j < keyLen; j++) {
            k = i + (j % keyLen);
            if (k >= len) {
                k -= len;
            }
            l = msg[k] - 'A';
            m = key[j] - 'A';
            n = (l + m) % 26;
            encryptedMsg[i] = (n + 'A') % 26 + 'A';
        }
    }

    // Print the encrypted message
    printf("%s", encryptedMsg);
}

// Function to decrypt the message
void decrypt(char *msg, char *key)
{
    int i, j, k, l, m, n, p, q, r;
    int len = strlen(msg);
    int keyLen = strlen(key);

    // Initialize the decrypted message
    char *decryptedMsg = (char *) malloc(len * sizeof(char));

    // Convert the message to lowercase
    for (i = 0; i < len; i++) {
        decryptedMsg[i] = tolower(msg[i]);
    }

    // Decrypt the message
    for (i = 0; i < len; i++) {
        for (j = 0; j < keyLen; j++) {
            k = i + (j % keyLen);
            if (k >= len) {
                k -= len;
            }
            l = msg[k] - 'A';
            m = key[j] - 'A';
            n = (l + m) % 26;
            decryptedMsg[i] = (n + 'A') % 26 + 'A';
        }
    }

    // Print the decrypted message
    printf("%s", decryptedMsg);
}

int main()
{
    srand(time(NULL));

    // Generate a random key
    char key[10] = "abcd1234";

    // Generate a random message
    char msg[100];
    for (int i = 0; i < 100; i++) {
        msg[i] = 'A' + rand() % 26;
    }

    // Encrypt the message
    encrypt(msg, key);

    // Decrypt the message
    decrypt(msg, key);

    return 0;
}