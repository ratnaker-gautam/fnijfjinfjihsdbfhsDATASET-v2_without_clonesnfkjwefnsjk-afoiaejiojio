//Falcon-180B DATASET v1.0 Category: Encryption ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 256
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
} EncryptionContext;

EncryptionContext initEncryptionContext(char* key, int key_length, char* message, int message_length) {
    EncryptionContext ctx;
    ctx.key_length = key_length;
    strncpy(ctx.key, key, MAX_KEY_LENGTH);
    ctx.message_length = message_length;
    strncpy(ctx.message, message, MAX_MESSAGE_LENGTH);
    return ctx;
}

void printEncryptionContext(EncryptionContext ctx) {
    printf("Key: %s\n", ctx.key);
    printf("Key Length: %d\n", ctx.key_length);
    printf("Message: %s\n", ctx.message);
    printf("Message Length: %d\n", ctx.message_length);
}

void encrypt(EncryptionContext ctx) {
    int i, j;
    for(i = 0, j = 0; i < ctx.message_length; i++) {
        ctx.message[i] = ctx.message[i] ^ ctx.key[j];
        j++;
        if(j >= ctx.key_length) {
            j = 0;
        }
    }
}

void decrypt(EncryptionContext ctx) {
    int i, j;
    for(i = 0, j = 0; i < ctx.message_length; i++) {
        ctx.message[i] = ctx.message[i] ^ ctx.key[j];
        j++;
        if(j >= ctx.key_length) {
            j = 0;
        }
    }
}

int main() {
    char key[] = "secret";
    int key_length = strlen(key);
    char message[] = "hello world";
    int message_length = strlen(message);

    EncryptionContext ctx = initEncryptionContext(key, key_length, message, message_length);

    printEncryptionContext(ctx);

    encrypt(ctx);

    printEncryptionContext(ctx);

    decrypt(ctx);

    printEncryptionContext(ctx);

    return 0;
}