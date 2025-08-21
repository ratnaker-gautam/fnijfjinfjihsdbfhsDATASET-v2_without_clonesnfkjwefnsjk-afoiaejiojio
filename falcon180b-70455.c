//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 16
#define MAX_BLOCK_SIZE 16

typedef struct block {
    unsigned char data[MAX_BLOCK_SIZE];
    int size;
} block;

typedef struct key {
    unsigned char data[MAX_KEY_SIZE];
    int size;
} key;

void generate_key(key* key) {
    srand(time(NULL));

    for(int i=0; i<MAX_KEY_SIZE; i++) {
        key->data[i] = rand() % 256;
    }

    key->size = MAX_KEY_SIZE;
}

void generate_block(block* block) {
    srand(time(NULL));

    for(int i=0; i<MAX_BLOCK_SIZE; i++) {
        block->data[i] = rand() % 256;
    }

    block->size = MAX_BLOCK_SIZE;
}

void print_block(block* block) {
    for(int i=0; i<block->size; i++) {
        printf("%02X ", block->data[i]);
    }
}

void encrypt(block* block, key* key) {
    int j=0;

    for(int i=0; i<block->size; i++) {
        block->data[i] ^= key->data[j];
        j++;

        if(j == key->size) {
            j = 0;
        }
    }
}

void decrypt(block* block, key* key) {
    int j=0;

    for(int i=0; i<block->size; i++) {
        block->data[i] ^= key->data[j];
        j++;

        if(j == key->size) {
            j = 0;
        }
    }
}

int main() {
    key key;
    block block;

    generate_key(&key);
    generate_block(&block);

    printf("Original block:\n");
    print_block(&block);

    encrypt(&block, &key);
    printf("\nEncrypted block:\n");
    print_block(&block);

    decrypt(&block, &key);
    printf("\nDecrypted block:\n");
    print_block(&block);

    return 0;
}