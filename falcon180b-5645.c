//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LEN 64
#define MAX_MSG_LEN 1024
#define ALPHABET_LEN 26
#define ALPHABET "abcdefghijklmnopqrstuvwxyz"

typedef struct {
    char key[MAX_KEY_LEN];
    char msg[MAX_MSG_LEN];
    char encrypted_msg[MAX_MSG_LEN];
} Message;

void generate_key(char* key, int key_len) {
    srand(time(NULL));
    for (int i = 0; i < key_len; i++) {
        key[i] = ALPHABET[rand() % ALPHABET_LEN];
    }
    key[key_len - 1] = '\0';
}

void encrypt_message(Message* message, char* key) {
    char* msg_ptr = message->msg;
    char* encrypted_msg_ptr = message->encrypted_msg;
    while (*msg_ptr!= '\0') {
        if (isalpha(*msg_ptr)) {
            *encrypted_msg_ptr = ((*msg_ptr - 'a') + (*key - 'a')) % ALPHABET_LEN + 'a';
        }
        else {
            *encrypted_msg_ptr = *msg_ptr;
        }
        msg_ptr++;
        encrypted_msg_ptr++;
    }
    *encrypted_msg_ptr = '\0';
}

void decrypt_message(Message* message, char* key) {
    char* encrypted_msg_ptr = message->encrypted_msg;
    char* msg_ptr = message->msg;
    while (*encrypted_msg_ptr!= '\0') {
        if (isalpha(*encrypted_msg_ptr)) {
            *msg_ptr = ((*encrypted_msg_ptr - 'a' - (*key - 'a' + ALPHABET_LEN)) % ALPHABET_LEN) + 'a';
        }
        else {
            *msg_ptr = *encrypted_msg_ptr;
        }
        encrypted_msg_ptr++;
        msg_ptr++;
    }
    *msg_ptr = '\0';
}

int main() {
    Message message;
    char key[MAX_KEY_LEN];
    generate_key(key, MAX_KEY_LEN);
    strcpy(message.key, key);
    printf("Enter a message to encrypt: ");
    fgets(message.msg, MAX_MSG_LEN, stdin);
    encrypt_message(&message, key);
    printf("Encrypted message: %s\n", message.encrypted_msg);
    decrypt_message(&message, key);
    printf("Decrypted message: %s\n", message.msg);
    return 0;
}