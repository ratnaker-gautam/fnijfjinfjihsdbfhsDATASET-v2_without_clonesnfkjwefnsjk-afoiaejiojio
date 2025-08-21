//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

typedef struct {
    char key[KEY_SIZE];
    char iv[BLOCK_SIZE];
} encryption_key;

void generate_key(char* key, int key_size) {
    srand(time(NULL));
    for(int i=0; i<key_size; i++) {
        key[i] = rand() % 256;
    }
}

void generate_iv(char* iv, int iv_size) {
    srand(time(NULL));
    for(int i=0; i<iv_size; i++) {
        iv[i] = rand() % 256;
    }
}

void encrypt_block(char* block, encryption_key* key) {
    int j = 0;
    for(int i=0; i<BLOCK_SIZE; i++) {
        block[i] ^= key->iv[j];
        j++;
        if(j == KEY_SIZE) {
            j = 0;
        }
    }
}

void decrypt_block(char* block, encryption_key* key) {
    int j = 0;
    for(int i=0; i<BLOCK_SIZE; i++) {
        block[i] ^= key->iv[j];
        j++;
        if(j == KEY_SIZE) {
            j = 0;
        }
    }
}

int main() {
    encryption_key key;
    generate_key(key.key, KEY_SIZE);
    generate_iv(key.iv, BLOCK_SIZE);

    //Encrypt file
    FILE* input_file = fopen("input.txt", "rb");
    FILE* output_file = fopen("output.bin", "wb");

    char block[BLOCK_SIZE];
    while(fread(block, 1, BLOCK_SIZE, input_file) == BLOCK_SIZE) {
        encrypt_block(block, &key);
        fwrite(block, 1, BLOCK_SIZE, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    //Decrypt file
    input_file = fopen("output.bin", "rb");
    output_file = fopen("decrypted.txt", "wb");

    while(fread(block, 1, BLOCK_SIZE, input_file) == BLOCK_SIZE) {
        decrypt_block(block, &key);
        fwrite(block, 1, BLOCK_SIZE, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}