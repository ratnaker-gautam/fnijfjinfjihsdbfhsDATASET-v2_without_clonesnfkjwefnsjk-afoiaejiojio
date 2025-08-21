//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LEN 16
#define MAX_MSG_LEN 1024
#define MAX_CIPHER_LEN (MAX_MSG_LEN + 16)

typedef struct {
    char key[MAX_KEY_LEN + 1];
    char msg[MAX_MSG_LEN + 1];
    char cipher[MAX_CIPHER_LEN + 1];
} message_t;

void generate_random_key(char* key) {
    int i;
    for(i=0; i<MAX_KEY_LEN; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[i] = '\0';
}

void generate_random_msg(char* msg) {
    int i;
    for(i=0; i<MAX_MSG_LEN; i++) {
        msg[i] = rand() % 26 + 'a';
    }
    msg[i] = '\0';
}

void encrypt(char* key, char* msg, char* cipher) {
    int i, j;
    for(i=0, j=0; i<strlen(msg); i++, j++) {
        if(isalpha(msg[i])) {
            cipher[j] = (key[isupper(msg[i])] - 'A') % 26 + 'A';
        } else {
            cipher[j] = msg[i];
        }
    }
    cipher[j] = '\0';
}

void decrypt(char* key, char* cipher, char* msg) {
    int i, j;
    for(i=0, j=0; i<strlen(cipher); i++, j++) {
        if(isalpha(cipher[i])) {
            msg[j] = (cipher[i] - key[isupper(cipher[i])] + 26) % 26 + 'A';
        } else {
            msg[j] = cipher[i];
        }
    }
    msg[j] = '\0';
}

int main() {
    message_t msg;
    srand(time(0));
    generate_random_key(msg.key);
    generate_random_msg(msg.msg);
    encrypt(msg.key, msg.msg, msg.cipher);
    printf("Encrypted message: %s\n", msg.cipher);
    decrypt(msg.key, msg.cipher, msg.msg);
    printf("Decrypted message: %s\n", msg.msg);
    return 0;
}