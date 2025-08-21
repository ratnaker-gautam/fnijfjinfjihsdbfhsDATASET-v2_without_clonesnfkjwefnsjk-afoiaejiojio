//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100000
#define PRIME 997

typedef struct {
    int a, b;
} PublicKey;

typedef struct {
    int x, y;
    int n;
} PrivateKey;

void generate_keys(PublicKey *public_key, PrivateKey *private_key) {
    int g, p, q, y;
    int i, j;

    for (i = 2; i <= MAX; i++) {
        if (i % 2 == 0) {
            continue;
        }
        for (j = 2; j <= MAX; j++) {
            if (j % 2 == 0) {
                continue;
            }
            if (i * j > MAX) {
                break;
            }
            if (i * j % 4!= 1) {
                continue;
            }
            p = i;
            q = j;
            break;
        }
    }

    g = 2;
    while (g == 1 || g == p - 1 || g == q - 1) {
        g = rand() % (p - 2) + 2;
    }

    public_key->a = g;
    public_key->b = p - 1;

    private_key->x = g;
    private_key->y = p - 1;
    private_key->n = p * q;
}

int encrypt(PublicKey public_key, int message) {
    return (int)pow(message, public_key.a) % public_key.b;
}

int decrypt(PrivateKey private_key, int ciphertext) {
    return (int)pow(ciphertext, private_key.y) % private_key.n;
}

int main() {
    PublicKey public_key;
    PrivateKey private_key;

    generate_keys(&public_key, &private_key);

    int message = 12345;
    int ciphertext = encrypt(public_key, message);
    int decrypted_message = decrypt(private_key, ciphertext);

    printf("Message: %d\n", message);
    printf("Ciphertext: %d\n", ciphertext);
    printf("Decrypted message: %d\n", decrypted_message);

    return 0;
}