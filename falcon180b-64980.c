//Falcon-180B DATASET v1.0 Category: Encryption ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 256
#define MAX_MSG_LEN 1000

int main() {
    char key[MAX_KEY_LEN];
    char msg[MAX_MSG_LEN];
    char encrypted_msg[MAX_MSG_LEN];
    int i, j, k, len;
    char ch;

    // Get the message to be encrypted
    printf("Enter the message to be encrypted: ");
    fgets(msg, MAX_MSG_LEN, stdin);
    len = strlen(msg);

    // Get the encryption key
    printf("Enter the encryption key: ");
    fgets(key, MAX_KEY_LEN, stdin);
    len = strlen(key);

    // Encrypt the message
    i = 0;
    j = 0;
    while (i < len) {
        ch = tolower(msg[i]);
        if (isalpha(ch)) {
            k = 0;
            while (key[k]!= '\0') {
                if (tolower(key[k]) == ch) {
                    encrypted_msg[j++] = ch;
                    break;
                }
                k++;
            }
        }
        else {
            encrypted_msg[j++] = msg[i];
        }
        i++;
    }
    encrypted_msg[j] = '\0';

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_msg);

    return 0;
}