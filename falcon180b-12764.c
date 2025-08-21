//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 32
#define MAX_FILE_SIZE (1024 * 1024)

typedef struct {
    char key[MAX_KEY_LEN + 1];
    unsigned int seed;
} EncryptionContext;

void generate_key(EncryptionContext* ctx) {
    char key_buffer[MAX_KEY_LEN + 1];
    for (int i = 0; i < MAX_KEY_LEN; i++) {
        key_buffer[i] = rand() % 26 + 'a';
    }
    key_buffer[MAX_KEY_LEN] = '\0';
    strcpy(ctx->key, key_buffer);
    ctx->seed = rand();
}

void encrypt_file(EncryptionContext* ctx, FILE* input, FILE* output) {
    unsigned int seed = ctx->seed;
    char buffer[MAX_FILE_SIZE];
    while (fread(buffer, sizeof(char), MAX_FILE_SIZE, input) > 0) {
        for (int i = 0; i < strlen(buffer); i++) {
            buffer[i] ^= ctx->key[seed % strlen(ctx->key)];
            seed += buffer[i];
        }
        fwrite(buffer, sizeof(char), strlen(buffer), output);
    }
}

void decrypt_file(EncryptionContext* ctx, FILE* input, FILE* output) {
    unsigned int seed = ctx->seed;
    char buffer[MAX_FILE_SIZE];
    while (fread(buffer, sizeof(char), MAX_FILE_SIZE, input) > 0) {
        for (int i = 0; i < strlen(buffer); i++) {
            buffer[i] ^= ctx->key[seed % strlen(ctx->key)];
            seed += buffer[i];
        }
        fwrite(buffer, sizeof(char), strlen(buffer), output);
    }
}

int main() {
    EncryptionContext ctx;
    generate_key(&ctx);

    FILE* input_file = fopen("input.txt", "rb");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE* output_file = fopen("output.txt", "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    encrypt_file(&ctx, input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("File encrypted successfully!\n");

    return 0;
}