//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define HASH_SIZE 32
#define HASH_ROUNDS 1000

typedef struct{
    char input[HASH_SIZE];
    char hash[HASH_SIZE];
    int rounds;
} hash_t;

void hash_init(hash_t *hash){
    memset(hash->input, 0, HASH_SIZE);
    memset(hash->hash, 0, HASH_SIZE);
    hash->rounds = 0;
}

void hash_update(hash_t *hash, char *input, int length){
    int i = 0;
    while(i < length && i < (HASH_SIZE - hash->rounds * HASH_ROUNDS)){
        hash->input[hash->rounds * HASH_ROUNDS + i] = input[i];
        i++;
        hash->rounds++;
    }
}

void hash_final(hash_t *hash, char *hash_value){
    int i = 0;
    while(i < HASH_SIZE){
        hash_value[i] = (char)hash->input[i];
        i++;
    }
}

int main(){
    hash_t hash;
    hash_init(&hash);

    char input[] = "This is a test string.";
    int input_length = strlen(input);

    hash_update(&hash, input, input_length);

    char hash_value[HASH_SIZE];
    hash_final(&hash, hash_value);

    printf("Input: %s\n", input);
    printf("Hash: ");
    for(int i = 0; i < HASH_SIZE; i++){
        printf("%02X", (int)hash_value[i]);
    }
    printf("\n");

    return 0;
}