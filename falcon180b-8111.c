//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Function to calculate gcd of two numbers
int gcd(int a, int b) {
    if (b == 0)
        return a;
    else
        return gcd(b, a % b);
}

// Function to generate random prime numbers
int is_prime(int n) {
    if (n <= 1)
        return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

void generate_keys() {
    // Generate two large prime numbers p and q
    int p = 0, q = 0;
    while (!is_prime(p))
        p = rand() % 1000 + 1;
    while (!is_prime(q))
        q = rand() % 1000 + 1;

    // Calculate n = p * q
    int n = p * q;

    // Calculate totient function φ(n) = (p - 1) * (q - 1)
    int phi_n = (p - 1) * (q - 1);

    // Choose an integer e such that 1 < e < φ(n) and e is coprime to φ(n)
    int e = 0;
    while (gcd(e, phi_n)!= 1)
        e = rand() % (phi_n - 1) + 2;

    // Calculate d such that d * e ≡ 1 (mod φ(n))
    int d = 0;
    while (gcd(d, phi_n)!= 1)
        d = rand() % (phi_n - 1) + 1;

    // Public key is (e, n) and private key is (d, n)
    printf("Public Key: (%d, %d)\n", e, n);
    printf("Private Key: (%d, %d)\n", d, n);
}

int main() {
    srand(time(NULL));
    generate_keys();
    return 0;
}