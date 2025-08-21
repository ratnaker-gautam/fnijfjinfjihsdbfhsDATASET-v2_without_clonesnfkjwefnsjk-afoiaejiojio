//Falcon-180B DATASET v1.0 Category: Encryption ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define KEY_LEN 32
#define MAX_MSG_LEN 1000

void generate_key(char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_LEN; i++) {
        char c = rand() % 26 + 'a';
        key[i] = c;
    }
    key[KEY_LEN] = '\0';
}

void encrypt(char *key, char *msg, char *enc_msg) {
    for (int i = 0; i < strlen(msg); i++) {
        if (isalpha(msg[i])) {
            char c = msg[i];
            if (isupper(c)) {
                c = 'A' + ((c - 'A' + 13) % 26);
            } else {
                c = 'a' + ((c - 'a' + 13) % 26);
            }
            enc_msg[i] = c;
        } else {
            enc_msg[i] = msg[i];
        }
    }
}

void decrypt(char *key, char *enc_msg, char *dec_msg) {
    for (int i = 0; i < strlen(enc_msg); i++) {
        if (isalpha(enc_msg[i])) {
            char c = enc_msg[i];
            if (isupper(c)) {
                c = 'A' + ((c - 'A' - 13 + 26) % 26);
            } else {
                c = 'a' + ((c - 'a' - 13 + 26) % 26);
            }
            dec_msg[i] = c;
        } else {
            dec_msg[i] = enc_msg[i];
        }
    }
}

int main() {
    char msg[MAX_MSG_LEN];
    char key[KEY_LEN + 1];
    char enc_msg[MAX_MSG_LEN];
    char dec_msg[MAX_MSG_LEN];

    printf("Enter a message to encrypt: ");
    fgets(msg, MAX_MSG_LEN, stdin);

    generate_key(key);
    printf("Key: %s\n", key);

    encrypt(key, msg, enc_msg);
    printf("Encrypted message: %s\n", enc_msg);

    decrypt(key, enc_msg, dec_msg);
    printf("Decrypted message: %s\n", dec_msg);

    return 0;
}