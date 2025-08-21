//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000
#define PRIME 17

int is_prime(int n);
void generate_keys(int *public_key, int *private_key);
int encrypt(int message, int public_key);
int decrypt(int ciphertext, int private_key);

int main() {
    int public_key, private_key, message, ciphertext, decrypted_message;

    srand(time(NULL));

    generate_keys(&public_key, &private_key);

    printf("Public key: %d\n", public_key);
    printf("Private key: %d\n", private_key);

    message = rand() % MAX;
    ciphertext = encrypt(message, public_key);
    printf("Ciphertext: %d\n", ciphertext);

    decrypted_message = decrypt(ciphertext, private_key);
    printf("Decrypted message: %d\n", decrypted_message);

    return 0;
}

int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }

    for (int i = 2; i <= n / 2; i++) {
        if (n % i == 0) {
            return 0;
        }
    }

    return 1;
}

void generate_keys(int *public_key, int *private_key) {
    int n, e, d;

    do {
        n = rand() % MAX + 1;
    } while (!is_prime(n));

    do {
        e = rand() % (n - 1) + 1;
    } while (!is_prime(e));

    d = (e * (n - 1) + 1) % n;

    *public_key = e;
    *private_key = d;
}

int encrypt(int message, int public_key) {
    return (message * public_key) % MAX;
}

int decrypt(int ciphertext, int private_key) {
    return (ciphertext * private_key) % MAX;
}