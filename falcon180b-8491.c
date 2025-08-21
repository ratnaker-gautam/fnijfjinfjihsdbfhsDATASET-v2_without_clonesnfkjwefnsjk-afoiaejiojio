//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_PLAIN_TEXT_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char plain_text[MAX_PLAIN_TEXT_LENGTH];
    int plain_text_length;
} message;

void generate_key(message *msg) {
    char key[MAX_KEY_LENGTH];
    int key_length = 0;

    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
        key_length++;
    }

    strcpy(msg->key, key);
    msg->key_length = key_length;
}

void encrypt(message *msg) {
    int i;
    for (i = 0; i < msg->plain_text_length; i++) {
        if (isalpha(msg->plain_text[i])) {
            msg->plain_text[i] = (msg->plain_text[i] - 'a' + msg->key_length) % 26 + 'a';
        }
    }
}

void decrypt(message *msg) {
    int i;
    for (i = 0; i < msg->plain_text_length; i++) {
        if (isalpha(msg->plain_text[i])) {
            msg->plain_text[i] = (msg->plain_text[i] - 'a' - msg->key_length + 26) % 26 + 'a';
        }
    }
}

int main() {
    int i;
    char plain_text[MAX_PLAIN_TEXT_LENGTH];
    message msg;

    printf("Enter plain text: ");
    fgets(plain_text, MAX_PLAIN_TEXT_LENGTH, stdin);

    strcpy(msg.plain_text, plain_text);
    msg.plain_text_length = strlen(plain_text);

    generate_key(&msg);

    printf("Encrypted text: ");
    for (i = 0; i < msg.plain_text_length; i++) {
        printf("%c", msg.plain_text[i]);
    }

    encrypt(&msg);

    printf("\nDecrypted text: ");
    for (i = 0; i < msg.plain_text_length; i++) {
        printf("%c", msg.plain_text[i]);
    }

    return 0;
}