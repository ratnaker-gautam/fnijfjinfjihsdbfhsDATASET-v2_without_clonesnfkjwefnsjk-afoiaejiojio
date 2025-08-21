//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 256
#define MAX_TEXT_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    size_t key_len;
    char text[MAX_TEXT_SIZE];
    size_t text_len;
} message;

message *message_create(const char *key, size_t key_len, const char *text, size_t text_len) {
    message *msg = malloc(sizeof(message));
    if (msg == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }
    msg->key_len = key_len;
    msg->text_len = text_len;
    strncpy(msg->key, key, msg->key_len);
    strncpy(msg->text, text, msg->text_len);
    return msg;
}

void message_destroy(message *msg) {
    free(msg);
}

void message_print(const message *msg) {
    printf("Key: %s\n", msg->key);
    printf("Text: %s\n", msg->text);
}

void message_encrypt(message *msg) {
    int i, j;
    for (i = 0, j = 0; i < msg->text_len; i++) {
        msg->text[i] = tolower(msg->text[i]);
        if (isalpha(msg->text[i])) {
            msg->text[i] = (msg->text[i] - 'a' + msg->key[j % msg->key_len] - 'a') % 26 + 'a';
            j++;
        }
    }
}

void message_decrypt(message *msg) {
    int i, j;
    for (i = 0, j = 0; i < msg->text_len; i++) {
        msg->text[i] = tolower(msg->text[i]);
        if (isalpha(msg->text[i])) {
            msg->text[i] = (msg->text[i] - msg->key[j % msg->key_len] - 'a' + 26) % 26 + 'a';
            j++;
        }
    }
}

int main() {
    message *msg = message_create("mysecretkey", strlen("mysecretkey"), "Hello, world!", strlen("Hello, world!"));
    message_print(msg);
    message_encrypt(msg);
    message_print(msg);
    message_decrypt(msg);
    message_print(msg);
    message_destroy(msg);
    return 0;
}