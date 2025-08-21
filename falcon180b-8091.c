//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_BYTES 1000

struct key_pair {
    int public_key;
    int private_key;
};

struct key_pair generate_keys() {
    struct key_pair key_pair;
    int rand_num;

    rand_num = rand() % 100;
    key_pair.public_key = rand_num;

    rand_num = rand() % 100;
    key_pair.private_key = rand_num;

    return key_pair;
}

int encrypt(int plain_text, int public_key) {
    int cipher_text;
    cipher_text = plain_text ^ public_key;
    return cipher_text;
}

int decrypt(int cipher_text, int private_key) {
    int plain_text;
    plain_text = cipher_text ^ private_key;
    return plain_text;
}

int main() {
    struct key_pair key_pair;
    int plain_text;
    int cipher_text;

    key_pair = generate_keys();

    printf("Public key: %d\n", key_pair.public_key);
    printf("Private key: %d\n", key_pair.private_key);

    plain_text = 100;
    cipher_text = encrypt(plain_text, key_pair.public_key);
    printf("Cipher text: %d\n", cipher_text);

    plain_text = decrypt(cipher_text, key_pair.private_key);
    printf("Plain text: %d\n", plain_text);

    return 0;
}