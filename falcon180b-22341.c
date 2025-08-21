//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024
#define PUBLIC_KEY "public_key.txt"
#define PRIVATE_KEY "private_key.txt"

typedef struct {
    int prime;
    int base;
} KeyPair;

void generateKeys(KeyPair* keyPair) {
    int i, j, flag = 0, base = 2, prime = 0;

    for (i = 2; i <= 9; i++) {
        base = i;
        prime = 0;
        for (j = 2; j <= MAX_SIZE; j++) {
            if (j % i == 0) {
                prime = 1;
                break;
            }
        }
        if (prime == 0) {
            keyPair->prime = i;
            keyPair->base = base;
            flag = 1;
            break;
        }
    }

    if (flag == 0) {
        printf("Error: Unable to generate keys.\n");
        exit(1);
    }
}

void writeKeys(KeyPair* keyPair, FILE* file) {
    fprintf(file, "Prime: %d\n", keyPair->prime);
    fprintf(file, "Base: %d\n", keyPair->base);
}

void readKeys(KeyPair* keyPair, FILE* file) {
    int i, j;

    for (i = 0; i < 2; i++) {
        fscanf(file, "%d", &j);
        if (i == 0) {
            keyPair->prime = j;
        } else {
            keyPair->base = j;
        }
    }
}

int main() {
    KeyPair keyPair;
    FILE* publicKey, *privateKey;

    generateKeys(&keyPair);

    publicKey = fopen(PUBLIC_KEY, "w+");
    privateKey = fopen(PRIVATE_KEY, "w+");

    if (publicKey == NULL || privateKey == NULL) {
        printf("Error: Unable to create files.\n");
        exit(1);
    }

    writeKeys(&keyPair, publicKey);
    writeKeys(&keyPair, privateKey);

    fclose(publicKey);
    fclose(privateKey);

    printf("Keys generated successfully!\n");

    return 0;
}