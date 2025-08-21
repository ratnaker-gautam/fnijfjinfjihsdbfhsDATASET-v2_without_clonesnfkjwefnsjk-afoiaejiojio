//MISTRAL-7B DATASET v1.0 Category: Cryptographic hash function ; Style: statistical
#include <openssl/sha.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define HASH_SIZE 32
typedef unsigned char byte;
typedef unsigned int u32;

void statHash(const byte* input, size_t length, byte output[HASH_SIZE]) {
    SHA256_CTX sha256;
    byte block[64];
    size_t index = 0, dataLength = length;

    SHA256_Init(&sha256);

    while (dataLength > 0) {
        if (dataLength >= 64) {
            SHA256_Update(&sha256, input, 64);
            input += 64;
            dataLength -= 64;
        } else {
            memset(block, 0, 64 - dataLength);
            memcpy(block, input, dataLength);
            SHA256_Update(&sha256, block, dataLength + 64);
            break;
        }
    }

    SHA256_Final(output, &sha256);
}

void printHex(const byte* data, size_t size) {
    size_t i;

    for (i = 0; i < size; ++i) {
        printf("%02X", data[i]);
    }
    printf("\n");
}

int main() {
    byte input[1024] = { 0 };
    byte output[HASH_SIZE] = { 0 };
    size_t len = 0;

    printf("Enter data to hash (max 1024 bytes):\n");
    fread(input, sizeof(byte), sizeof(input), stdin);
    len = strlen((const char*)input);
    if (len > sizeof(input)) {
        printf("Input data too long!\n");
        return 1;
    }

    statHash(input, len, output);
    printHex(output, HASH_SIZE);

    return 0;
}