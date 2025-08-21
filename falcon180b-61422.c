//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: retro
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define HASH_SIZE 32
#define ROUNDS 10000

typedef struct hash{
    unsigned char hash[HASH_SIZE];
}Hash;

void hash_init(Hash* hash){
    for(int i=0;i<HASH_SIZE;i++){
        hash->hash[i] = 0;
    }
}

void hash_update(Hash* hash,unsigned char* data,int data_len){
    for(int i=0;i<data_len;i++){
        hash->hash[i%HASH_SIZE] ^= data[i];
    }
}

void hash_final(Hash* hash){
    for(int i=0;i<HASH_SIZE;i++){
        hash->hash[i] = ((hash->hash[i])<<1) | 1;
    }
}

void hash_print(Hash* hash){
    for(int i=0;i<HASH_SIZE;i++){
        printf("%02X",hash->hash[i]);
    }
    printf("\n");
}

int main(){
    char* message = "This is a secret message";
    int message_len = strlen(message);

    Hash hash;
    hash_init(&hash);

    hash_update(&hash,(unsigned char*)message,message_len);
    hash_final(&hash);

    hash_print(&hash);

    return 0;
}