//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int n;
    int e;
    int d;
} PublicKey;

typedef struct {
    int n;
    int d;
} PrivateKey;

void generatePublicKey(PublicKey* key) {
    int p = 11, q = 13;
    int n = p * q;
    int phi = (p - 1) * (q - 1);
    int e = 17;
    while (gcd(e, phi)!= 1) {
        e++;
    }
    key->n = n;
    key->e = e;
    int d = modularInverse(e, phi);
    key->d = d;
}

void generatePrivateKey(PrivateKey* key, PublicKey* pubKey) {
    key->n = pubKey->n;
    key->d = pubKey->d;
}

int gcd(int a, int b) {
    while (b!= 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int modularInverse(int a, int m) {
    int x, y, d;
    int gcd_val = gcd(a, m);
    if (gcd_val == 1) {
        return 1;
    }
    for (x = 1, d = 0; d == 0; x++) {
        d = gcd(x, m);
    }
    y = (x - 1) / d;
    return ((a * y) % m + m) % m;
}

void encrypt(int plainText, PublicKey* key, int* cipherText) {
    int n = key->n;
    int e = key->e;
    int m = plainText;
    int c = (int)pow(m, e) % n;
    *cipherText = c;
}

void decrypt(int cipherText, PrivateKey* key, int* plainText) {
    int n = key->n;
    int d = key->d;
    int c = cipherText;
    int m = (int)pow(c, d) % n;
    *plainText = m;
}

int main() {
    PublicKey pubKey;
    PrivateKey privKey;
    generatePublicKey(&pubKey);
    generatePrivateKey(&privKey, &pubKey);

    int plainText = 42;
    int cipherText;
    encrypt(plainText, &pubKey, &cipherText);

    int decryptedText;
    decrypt(cipherText, &privKey, &decryptedText);

    printf("Plain Text: %d\n", plainText);
    printf("Encrypted Text: %d\n", cipherText);
    printf("Decrypted Text: %d\n", decryptedText);

    return 0;
}