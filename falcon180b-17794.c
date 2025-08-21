//Falcon-180B DATASET v1.0 Category: Encryption ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LEN 100
#define MAX_MSG_LEN 1000

void generate_key(char* key, int len) {
    for (int i = 0; i < len; i++) {
        key[i] = rand() % 26 + 'a'; // generate random lowercase letter
    }
    key[len] = '\0'; // null terminate the string
}

void encrypt(char* msg, char* key, char* enc_msg) {
    int msg_len = strlen(msg);
    int key_len = strlen(key);
    int enc_len = msg_len + 1; // add 1 for null terminator
    enc_msg[0] = '\0';

    for (int i = 0; i < msg_len; i++) {
        int j = (int)msg[i] - 'a';
        int k = (int)key[i % key_len] - 'a';
        int sum = j + k;
        if (sum > 25) {
            sum -= 26;
        }
        enc_msg[i] = sum + 'a';
    }
}

void decrypt(char* enc_msg, char* key, char* dec_msg) {
    int enc_len = strlen(enc_msg);
    int key_len = strlen(key);
    int dec_len = enc_len - 1; // subtract 1 for null terminator
    dec_msg[0] = '\0';

    for (int i = 0; i < enc_len; i++) {
        int j = (int)enc_msg[i] - 'a';
        int k = (int)key[i % key_len] - 'a';
        int sum = j - k;
        if (sum < 0) {
            sum += 26;
        }
        dec_msg[i] = sum + 'a';
    }
}

int main() {
    srand(time(NULL));
    char msg[MAX_MSG_LEN];
    char key[MAX_KEY_LEN];
    char enc_msg[MAX_MSG_LEN];
    char dec_msg[MAX_MSG_LEN];

    printf("Enter a message to encrypt: ");
    fgets(msg, MAX_MSG_LEN, stdin);
    msg[strcspn(msg, "\n")] = '\0'; // remove newline character

    generate_key(key, strlen(msg));
    encrypt(msg, key, enc_msg);

    printf("Encrypted message: %s\n", enc_msg);

    decrypt(enc_msg, key, dec_msg);
    printf("Decrypted message: %s\n", dec_msg);

    return 0;
}