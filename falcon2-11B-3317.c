//Falcon2-11B DATASET v1.0 Category: Encryption ; Style: innovative
#include <stdio.h>
#include <string.h>
#define MAX_MSG_LEN 100
#define KEY_SIZE 5

void encrypt_message(char* msg, char* key, char* encoded_msg) {
    int len = strlen(msg);
    int shift = (key[0] - '0') % 26;
    for (int i = 0; i < len; i++) {
        int index = msg[i] - 'a';
        if (index < 0 || index >= 26) {
            printf("Invalid character in message\n");
            return;
        }
        index += shift;
        if (index < 0 || index >= 26) {
            printf("Invalid character in encoded message\n");
            return;
        }
        encoded_msg[i] = 'a' + index;
    }
    encoded_msg[len] = '\0';
}

void decrypt_message(char* encoded_msg, char* key, char* decoded_msg) {
    int len = strlen(encoded_msg);
    int shift = (key[0] - '0') % 26;
    for (int i = 0; i < len; i++) {
        int index = encoded_msg[i] - 'a';
        if (index < 0 || index >= 26) {
            printf("Invalid character in encoded message\n");
            return;
        }
        index -= shift;
        if (index < 0 || index >= 26) {
            printf("Invalid character in decoded message\n");
            return;
        }
        decoded_msg[i] = 'a' + index;
    }
    decoded_msg[len] = '\0';
}

int main() {
    char msg[MAX_MSG_LEN];
    char key[KEY_SIZE];
    char encoded_msg[MAX_MSG_LEN];
    char decoded_msg[MAX_MSG_LEN];

    printf("Enter the secret message: ");
    fgets(msg, sizeof(msg), stdin);
    printf("Enter the key: ");
    fgets(key, sizeof(key), stdin);

    encrypt_message(msg, key, encoded_msg);
    printf("Encoded message: %s\n", encoded_msg);

    decrypt_message(encoded_msg, key, decoded_msg);
    printf("Decoded message: %s\n", decoded_msg);

    return 0;
}