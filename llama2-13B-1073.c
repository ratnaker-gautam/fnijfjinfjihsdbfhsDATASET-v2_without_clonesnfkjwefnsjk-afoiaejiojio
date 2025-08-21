//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

typedef struct {
    char key[KEY_SIZE];
    char message[MESSAGE_SIZE];
} message_t;

void init_key(message_t *msg) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        msg->key[i] = (i % 2) ? 'A' : 'a';
    }
}

void encrypt(message_t *msg) {
    int i, j;
    char temp;
    for (i = 0; i < MESSAGE_SIZE; i++) {
        temp = msg->message[i];
        for (j = 0; j < KEY_SIZE; j++) {
            if (temp ^ msg->key[j]) {
                msg->message[i] = (char)(temp + (msg->key[j] - 'A') % 26);
                break;
            }
        }
    }
}

void decrypt(message_t *msg) {
    int i, j;
    char temp;
    for (i = 0; i < MESSAGE_SIZE; i++) {
        temp = msg->message[i];
        for (j = 0; j < KEY_SIZE; j++) {
            if (temp > 'Z') {
                temp -= 26;
            } else {
                temp++;
            }
            if (temp == msg->key[j]) {
                msg->message[i] = (char)(temp + 'A');
                break;
            }
        }
    }
}

int main() {
    message_t msg;
    init_key(&msg);
    printf("Enter message: ");
    fgets(msg.message, MESSAGE_SIZE, stdin);
    encrypt(&msg);
    printf("Encrypted message: ");
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        printf("%c", msg.message[i]);
    }
    printf("\n");
    decrypt(&msg);
    printf("Decrypted message: ");
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        printf("%c", msg.message[i]);
    }
    printf("\n");
    return 0;
}