//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BYTES 1024
#define MAX_NUM_BITS (MAX_NUM_BYTES*8)

// function for generating random prime numbers
int is_prime(int n) {
    if(n <= 1) {
        return 0;
    }
    for(int i=2; i*i<=n; i++) {
        if(n%i == 0) {
            return 0;
        }
    }
    return 1;
}

int generate_random_prime(int num_bits) {
    int num = rand() % (MAX_NUM_BITS-num_bits) + num_bits;
    while(!is_prime(num)) {
        num = rand() % (MAX_NUM_BITS-num_bits) + num_bits;
    }
    return num;
}

// function for generating public and private keys
void generate_keys(int* public_key, int* private_key, int num_bits) {
    *public_key = generate_random_prime(num_bits);
    *private_key = generate_random_prime(num_bits);
}

// function for encrypting message using public key
void encrypt_message(char* message, int public_key, char* encrypted_message) {
    int num_bytes = strlen(message);
    int num_bits = num_bytes * 8;
    int* message_bits = (int*) malloc(num_bytes * sizeof(int));
    for(int i=0; i<num_bytes; i++) {
        message_bits[i] = message[i] - 'a';
    }
    for(int i=0; i<num_bytes; i++) {
        message_bits[i] = message_bits[i] ^ public_key;
    }
    for(int i=0; i<num_bytes; i++) {
        encrypted_message[i] = message_bits[i] + 'a';
    }
    free(message_bits);
}

// function for decrypting message using private key
void decrypt_message(char* encrypted_message, int private_key, char* decrypted_message) {
    int num_bytes = strlen(encrypted_message);
    int num_bits = num_bytes * 8;
    int* message_bits = (int*) malloc(num_bytes * sizeof(int));
    for(int i=0; i<num_bytes; i++) {
        message_bits[i] = encrypted_message[i] - 'a';
    }
    for(int i=0; i<num_bytes; i++) {
        message_bits[i] = message_bits[i] ^ private_key;
    }
    for(int i=0; i<num_bytes; i++) {
        decrypted_message[i] = message_bits[i] + 'a';
    }
    free(message_bits);
}

int main() {
    srand(time(NULL));
    int num_bits = 256;
    int public_key, private_key;
    generate_keys(&public_key, &private_key, num_bits);
    char message[MAX_NUM_BYTES];
    printf("Enter message to encrypt: ");
    scanf("%s", message);
    char encrypted_message[MAX_NUM_BYTES];
    encrypt_message(message, public_key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);
    char decrypted_message[MAX_NUM_BYTES];
    decrypt_message(encrypted_message, private_key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);
    return 0;
}