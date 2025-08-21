//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_IV_SIZE 16
#define MAX_DATA_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    char iv[MAX_IV_SIZE];
} aes_ctx;

void aes_encrypt(aes_ctx* ctx, char* data, int data_size) {
    int i, j;
    char state[MAX_DATA_SIZE];
    memset(state, 0, sizeof(state));
    for (i = 0, j = 0; i < data_size; i++) {
        state[j++] = data[i] ^ ctx->iv[i % MAX_IV_SIZE];
    }
    for (i = 0; i < data_size; i++) {
        data[i] = state[i];
    }
}

void aes_decrypt(aes_ctx* ctx, char* data, int data_size) {
    int i, j;
    char state[MAX_DATA_SIZE];
    memset(state, 0, sizeof(state));
    for (i = 0, j = 0; i < data_size; i++) {
        state[j++] = data[i] ^ ctx->iv[i % MAX_IV_SIZE];
    }
    for (i = 0; i < data_size; i++) {
        data[i] = state[i];
    }
}

int main() {
    aes_ctx ctx;
    char key[MAX_KEY_SIZE] = "mysecretkey";
    char iv[MAX_IV_SIZE] = "mysecretiv";
    char data[MAX_DATA_SIZE] = "mysecretdata";
    memcpy(ctx.key, key, strlen(key));
    memcpy(ctx.iv, iv, strlen(iv));
    aes_encrypt(&ctx, data, strlen(data));
    printf("encrypted data: %s\n", data);
    aes_decrypt(&ctx, data, strlen(data));
    printf("decrypted data: %s\n", data);
    return 0;
}