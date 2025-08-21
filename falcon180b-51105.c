//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000

int generate_key(int *public_key, int *private_key) {
    int p, q, n, phi, d;
    int gcd(int a, int b) {
        if (b == 0)
            return a;
        return gcd(b, a % b);
    }

    srand(time(0));
    p = rand() % MAX_NUM + 1;
    q = rand() % MAX_NUM + 1;
    n = p * q;
    phi = (p - 1) * (q - 1);

    for (int i = 2; i <= phi; i++) {
        if (gcd(i, phi) == 1) {
            d = i;
            break;
        }
    }

    if (d == 1) {
        printf("Public Key: %d\n", p);
        printf("Private Key: %d\n", d);
        *public_key = p;
        *private_key = d;
        return 1;
    } else {
        return 0;
    }
}

int encrypt(int message, int public_key) {
    int n = public_key;
    int ciphertext = (message * message) % n;
    return ciphertext;
}

int decrypt(int ciphertext, int private_key) {
    int n = (ciphertext - 1) / private_key + 1;
    int plaintext = (ciphertext - 1) % n;
    return plaintext;
}

int main() {
    int public_key, private_key;
    int message, ciphertext, plaintext;

    if (generate_key(&public_key, &private_key)) {
        printf("Public Key: %d\n", public_key);
        printf("Private Key: %d\n", private_key);

        printf("Enter Message: ");
        scanf("%d", &message);

        ciphertext = encrypt(message, public_key);
        printf("Ciphertext: %d\n", ciphertext);

        plaintext = decrypt(ciphertext, private_key);
        printf("Plaintext: %d\n", plaintext);
    } else {
        printf("Key generation failed\n");
    }

    return 0;
}