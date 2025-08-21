//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: post-apocalyptic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<math.h>
#include<ctype.h>
#define KEY_LENGTH 16
#define BLOCK_SIZE 8
#define CHAR_SET_SIZE 256
#define ROUNDS 100

unsigned char key[KEY_LENGTH];
unsigned char plaintext[BLOCK_SIZE];
unsigned char ciphertext[BLOCK_SIZE];

void generateKey() {
    int i;
    srand(time(NULL));
    for(i=0;i<KEY_LENGTH;i++) {
        key[i] = rand() % CHAR_SET_SIZE;
    }
}

void encryptBlock() {
    int i,j,sum=0;
    for(i=0;i<BLOCK_SIZE;i++) {
        plaintext[i] = plaintext[i] ^ key[i];
    }
    for(i=0;i<ROUNDS;i++) {
        for(j=0;j<BLOCK_SIZE;j++) {
            sum += plaintext[j];
            plaintext[j] = plaintext[j] ^ ((sum & 0xFF) + key[i]);
        }
    }
}

void decryptBlock() {
    int i,j,sum=0;
    for(i=0;i<BLOCK_SIZE;i++) {
        ciphertext[i] = ciphertext[i] ^ key[i];
    }
    for(i=0;i<ROUNDS;i++) {
        for(j=0;j<BLOCK_SIZE;j++) {
            sum += ciphertext[j];
            ciphertext[j] = ciphertext[j] ^ ((sum & 0xFF) + key[i]);
        }
    }
}

void encrypt() {
    int i;
    for(i=0;i<BLOCK_SIZE;i++) {
        plaintext[i] = getchar();
    }
    encryptBlock();
    for(i=0;i<BLOCK_SIZE;i++) {
        printf("%c",ciphertext[i]);
    }
}

void decrypt() {
    int i;
    for(i=0;i<BLOCK_SIZE;i++) {
        ciphertext[i] = getchar();
    }
    decryptBlock();
    for(i=0;i<BLOCK_SIZE;i++) {
        printf("%c",plaintext[i]);
    }
}

int main() {
    generateKey();
    int choice;
    do {
        printf("Enter 1 for encryption and 2 for decryption:\n");
        scanf("%d",&choice);
        if(choice == 1) {
            encrypt();
        }
        else if(choice == 2) {
            decrypt();
        }
        else {
            printf("Invalid choice!\n");
        }
    } while(choice!= 3);
    return 0;
}