//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BYTES 100
#define PUBLIC_KEY_BYTES 4
#define PRIVATE_KEY_BYTES 16

typedef struct {
    unsigned char bytes[PRIVATE_KEY_BYTES];
} PrivateKey;

typedef struct {
    unsigned char bytes[PUBLIC_KEY_BYTES];
} PublicKey;

PrivateKey generatePrivateKey() {
    PrivateKey privateKey;
    for (int i = 0; i < PRIVATE_KEY_BYTES; i++) {
        privateKey.bytes[i] = rand() % 256;
    }
    return privateKey;
}

PublicKey generatePublicKey(PrivateKey privateKey) {
    PublicKey publicKey;
    int gcdResult = 0;
    int i = 0;
    do {
        publicKey.bytes[i] = rand() % 256;
        i++;
    } while (i < PUBLIC_KEY_BYTES);

    do {
        publicKey.bytes[0] = rand() % 256;
    } while (gcd(publicKey.bytes[0], privateKey.bytes[3])!= 1);

    i = 1;
    do {
        publicKey.bytes[i] = rand() % 256;
        i++;
    } while (i < PUBLIC_KEY_BYTES);

    return publicKey;
}

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

int main() {
    srand(time(NULL));

    PrivateKey privateKey = generatePrivateKey();
    PublicKey publicKey = generatePublicKey(privateKey);

    printf("Private Key:\n");
    for (int i = 0; i < PRIVATE_KEY_BYTES; i++) {
        printf("%d ", privateKey.bytes[i]);
    }
    printf("\n");

    printf("Public Key:\n");
    for (int i = 0; i < PUBLIC_KEY_BYTES; i++) {
        printf("%d ", publicKey.bytes[i]);
    }
    printf("\n");

    return 0;
}