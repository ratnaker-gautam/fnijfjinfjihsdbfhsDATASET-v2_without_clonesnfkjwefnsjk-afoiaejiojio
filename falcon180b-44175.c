//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_SIZE 32

typedef struct {
    char *message;
    unsigned char hash[HASH_SIZE];
} hash_t;

void hash_init(hash_t *hash) {
    hash->message = NULL;
    memset(hash->hash, 0, HASH_SIZE);
}

void hash_update(hash_t *hash, const char *message) {
    if (hash->message == NULL) {
        hash->message = strdup(message);
    } else {
        char *new_message = realloc(hash->message, strlen(hash->message) + strlen(message) + 1);
        if (new_message == NULL) {
            fprintf(stderr, "Error: Out of memory\n");
            exit(1);
        }
        hash->message = new_message;
        strcat(hash->message, message);
    }
}

void hash_final(hash_t *hash, unsigned char *digest) {
    if (hash->message == NULL) {
        fprintf(stderr, "Error: No message provided\n");
        exit(1);
    }
    size_t message_len = strlen(hash->message);
    char *message_copy = malloc(message_len + 1);
    if (message_copy == NULL) {
        fprintf(stderr, "Error: Out of memory\n");
        exit(1);
    }
    strcpy(message_copy, hash->message);
    free(hash->message);
    hash->message = NULL;
    memset(digest, 0, HASH_SIZE);
    unsigned long long int hash_value = 0xdeadbeef;
    for (int i = 0; i < message_len; i++) {
        hash_value = (hash_value * 31) ^ (unsigned char)message_copy[i];
    }
    for (int i = 0; i < HASH_SIZE; i++) {
        digest[i] = (unsigned char)(hash_value >> (i * 8));
    }
    free(message_copy);
}

int main() {
    hash_t hash;
    hash_init(&hash);
    hash_update(&hash, "Hello, world!");
    unsigned char digest[HASH_SIZE];
    hash_final(&hash, digest);
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");
    return 0;
}