//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

typedef struct {
    int n;
    int e;
} PublicKey;

typedef struct {
    int n;
    int d;
} PrivateKey;

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

int modpow(int base, int exponent, int modulus) {
    int result = 1;
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * base) % modulus;
        }
        exponent /= 2;
        base = (base * base) % modulus;
    }
    return result;
}

void generate_keys(PublicKey *public_key, PrivateKey *private_key) {
    int p = 0, q = 0, phi = 0, d = 0, e = 0;

    do {
        p = rand() % MAX_SIZE + 2;
        q = rand() % MAX_SIZE + 1;
        phi = (p - 1) * (q - 1);
    } while (gcd(phi, e)!= 1);

    e = rand() % phi + 1;
    d = modpow(e, -1, phi);

    public_key->n = p * q;
    public_key->e = e;

    private_key->n = p * q;
    private_key->d = d;
}

int encrypt(int message, PublicKey public_key) {
    return modpow(message, public_key.e, public_key.n);
}

int decrypt(int ciphertext, PrivateKey private_key) {
    return modpow(ciphertext, private_key.d, private_key.n);
}

int main() {
    PublicKey public_key;
    PrivateKey private_key;

    generate_keys(&public_key, &private_key);

    int message = 42;
    int ciphertext = encrypt(message, public_key);
    int decrypted_message = decrypt(ciphertext, private_key);

    printf("Message: %d\n", message);
    printf("Ciphertext: %d\n", ciphertext);
    printf("Decrypted message: %d\n", decrypted_message);

    return 0;
}