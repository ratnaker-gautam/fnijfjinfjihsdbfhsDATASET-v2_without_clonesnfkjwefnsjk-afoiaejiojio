//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_SIZE 32
#define HASH_ALGORITHM "SHA256"
#define HASH_OUTPUT "0123456789abcdef"

/* Function to convert a hexadecimal string to a byte array */
void hex_to_byte(char *hex, unsigned char *byte, int len) {
    for (int i = 0; i < len; i++) {
        char s[3] = { hex[i * 2], hex[i * 2 + 1], '\0' };
        sscanf(s, "%2hhx", &byte[i]);
    }
}

/* Function to generate a cryptographic hash */
void hash(char *input, char *output) {
    unsigned char hash[HASH_SIZE];
    int len = strlen(input);
    char *hex = malloc(len * 2 + 1);
    char *output_hex = malloc(HASH_SIZE * 2 + 1);

    /* Convert input string to hexadecimal string */
    for (int i = 0; i < len; i++) {
        sprintf(hex + i * 2, "%02x", input[i]);
    }

    /* Hash the hexadecimal string */
    if (strcmp(HASH_ALGORITHM, "SHA256") == 0) {
        SHA256(input, len, hash);
    } else if (strcmp(HASH_ALGORITHM, "SHA384") == 0) {
        SHA384(input, len, hash);
    } else if (strcmp(HASH_ALGORITHM, "SHA512") == 0) {
        SHA512(input, len, hash);
    } else {
        printf("Invalid hash algorithm: %s\n", HASH_ALGORITHM);
        exit(1);
    }

    /* Convert hash to hexadecimal string */
    for (int i = 0; i < HASH_SIZE; i++) {
        sprintf(output_hex + i * 2, "%02x", hash[i]);
    }

    /* Convert hexadecimal string to byte array */
    hex_to_byte(output_hex, output, HASH_SIZE);

    free(hex);
    free(output_hex);
}

int main() {
    char input[100];
    char output[HASH_SIZE * 2 + 1];

    printf("Enter input string: ");
    scanf("%s", input);

    hash(input, output);

    printf("Hash: %s\n", output);

    return 0;
}