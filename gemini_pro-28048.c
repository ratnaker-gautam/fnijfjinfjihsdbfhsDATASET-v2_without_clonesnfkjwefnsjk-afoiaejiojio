//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

typedef unsigned char byte;
typedef unsigned long dword;
typedef unsigned long long qword;

#define TURN(x) ((x) >> (sizeof(dword) * 8 / 2)) | ((x) << (sizeof(dword) * 8 / 2))

qword keys[2];

void init_keys() {
    srand(time(NULL));
    keys[0] = (qword)rand() | ((qword)rand() << 32);
    keys[1] = (qword)rand() | ((qword)rand() << 32);
}

void turn_keys() {
    keys[0] = TURN(keys[0]);
    keys[1] = TURN(keys[1]);
}

void encrypt_block(byte *block) {
    dword *dw = (dword *)block;
    qword *qw = (qword *)block;
    *qw ^= keys[0];
    *dw = TURN(*dw);
    *qw ^= keys[1];
}

void decrypt_block(byte *block) {
    dword *dw = (dword *)block;
    qword *qw = (qword *)block;
    *qw ^= keys[1];
    *dw = TURN(*dw);
    *qw ^= keys[0];
}

int main() {
    byte text[] = "Hello, world!";
    byte ciphertext[sizeof(text)];
    byte plaintext[sizeof(text)];
    init_keys();
    encrypt_block(ciphertext);
    decrypt_block(plaintext);
    printf("Original text: %s\n", text);
    printf("Ciphertext: ");
    for (int i = 0; i < sizeof(ciphertext); i++) {
        printf("%02X", ciphertext[i]);
    }
    printf("\n");
    printf("Plaintext: %s\n", plaintext);
    return 0;
}