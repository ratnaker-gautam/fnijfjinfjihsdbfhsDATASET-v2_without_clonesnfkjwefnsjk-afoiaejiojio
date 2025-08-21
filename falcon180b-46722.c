//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: Ada Lovelace
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8
#define IV_SIZE 8

typedef struct{
    char key[KEY_SIZE];
    char iv[IV_SIZE];
}cipher_t;

void set_key(char key[KEY_SIZE], char iv[IV_SIZE]){
    int i;
    for(i=0;i<KEY_SIZE;i++){
        key[i] ^= 'K';
    }
    for(i=0;i<IV_SIZE;i++){
        iv[i] ^= 'I';
    }
}

void encrypt(char plaintext[BLOCK_SIZE], char ciphertext[BLOCK_SIZE], char key[KEY_SIZE], char iv[IV_SIZE]){
    int i;
    for(i=0;i<BLOCK_SIZE;i++){
        plaintext[i] ^= key[i%KEY_SIZE];
        ciphertext[i] = plaintext[i] ^ iv[i%IV_SIZE];
    }
}

void decrypt(char ciphertext[BLOCK_SIZE], char plaintext[BLOCK_SIZE], char key[KEY_SIZE], char iv[IV_SIZE]){
    int i;
    for(i=0;i<BLOCK_SIZE;i++){
        plaintext[i] = ciphertext[i] ^ iv[i%IV_SIZE];
        ciphertext[i] = plaintext[i] ^ key[i%KEY_SIZE];
    }
}

int main(){
    char plaintext[BLOCK_SIZE] = "The quick brown fox jumps over the lazy dog. ";
    char ciphertext[BLOCK_SIZE];
    cipher_t cipher;
    set_key(cipher.key, cipher.iv);
    encrypt(plaintext, ciphertext, cipher.key, cipher.iv);
    printf("Encrypted Text: %s\n", ciphertext);
    decrypt(ciphertext, plaintext, cipher.key, cipher.iv);
    printf("Decrypted Text: %s\n", plaintext);
    return 0;
}