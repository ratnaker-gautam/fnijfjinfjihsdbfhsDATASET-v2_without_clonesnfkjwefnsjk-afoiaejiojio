//Falcon-180B DATASET v1.0 Category: Encryption ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8
#define ALPHABET_SIZE 26

void generate_key(char *key){
    int i;
    for(i=0;i<KEY_LENGTH;i++){
        key[i] = rand()%26 + 'a';
    }
    key[KEY_LENGTH] = '\0';
}

void encrypt(char *message, char *key){
    int i,j,k;
    char block[BLOCK_SIZE+1];
    for(i=0;i<strlen(message);i++){
        block[i%BLOCK_SIZE] = tolower(message[i]);
        if(i%BLOCK_SIZE == BLOCK_SIZE-1){
            encrypt_block(block,key);
            for(j=0;j<BLOCK_SIZE;j++){
                message[i-j] = block[j];
            }
        }
    }
    message[strlen(message)] = '\0';
}

void encrypt_block(char *block, char *key){
    int i,j;
    for(i=0;i<BLOCK_SIZE;i++){
        block[i] = block[i] + key[i%KEY_LENGTH];
        if(block[i] > 'z'){
            block[i] = block[i] - 26;
        }
    }
}

int main(){
    char message[1000],key[KEY_LENGTH+1];
    printf("Enter message to encrypt: ");
    scanf("%s",message);
    generate_key(key);
    printf("Key: %s\n",key);
    encrypt(message,key);
    printf("Encrypted message: %s\n",message);
    return 0;
}