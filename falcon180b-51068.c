//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 16
#define MAX_MSG_LEN 100

typedef struct {
    char key[MAX_KEY_LEN];
    char msg[MAX_MSG_LEN];
    char encrypted_msg[MAX_MSG_LEN];
} message;

void generate_key(message *m) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>?";
    int key_len = rand() % MAX_KEY_LEN + 1;
    for(int i=0; i<key_len; i++) {
        m->key[i] = charset[rand() % strlen(charset)];
    }
    m->key[key_len] = 0;
}

void encrypt_message(message *m) {
    int i, j;
    for(i=0, j=0; i<strlen(m->msg); i++) {
        if(isalpha(m->msg[i])) {
            m->encrypted_msg[j++] = (m->msg[i] + m->key[i%MAX_KEY_LEN]) % 26 + 'A';
        }
        else {
            m->encrypted_msg[j++] = m->msg[i];
        }
    }
    m->encrypted_msg[j] = 0;
}

void decrypt_message(message *m) {
    int i, j;
    for(i=0, j=0; i<strlen(m->encrypted_msg); i++) {
        if(isalpha(m->encrypted_msg[i])) {
            m->msg[j++] = ((m->encrypted_msg[i] - m->key[i%MAX_KEY_LEN]) % 26 + 'A');
        }
        else {
            m->msg[j++] = m->encrypted_msg[i];
        }
    }
    m->msg[j] = 0;
}

int main() {
    message msg;
    generate_key(&msg);
    printf("Your secret key is: %s\n", msg.key);
    printf("Enter your message: ");
    scanf("%s", msg.msg);
    encrypt_message(&msg);
    printf("Encrypted message: %s\n", msg.encrypted_msg);
    decrypt_message(&msg);
    printf("Decrypted message: %s\n", msg.msg);
    return 0;
}