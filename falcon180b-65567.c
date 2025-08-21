//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <math.h>

#define N 101
#define E 3
#define D 103

// Function to calculate gcd
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to calculate modular exponentiation
int modexpo(int a, int b, int c) {
    int res = 1;
    a = a % c;
    while (b > 0) {
        if (b % 2 == 1)
            res = (res * a) % c;
        a = (a * a) % c;
        b = b / 2;
    }
    return res;
}

// Function to generate public and private keys
void gen_keys() {
    int phi = (E - 1) * D;
    int g = 1;
    for (int i = 2; i <= phi; i++) {
        if (gcd(i, phi) == 1) {
            g = i;
            break;
        }
    }

    int x = modexpo(g, E, phi);
    printf("Public key: (%d, %d)\n", E, phi);
    printf("Private key: (%d, %d)\n", x, phi);
}

// Function to encrypt message
void encrypt(int m, int e, int n) {
    int c = modexpo(m, e, n);
    printf("Encrypted message: %d\n", c);
}

// Function to decrypt message
void decrypt(int c, int d, int n) {
    int m = modexpo(c, d, n);
    printf("Decrypted message: %d\n", m);
}

int main() {
    printf("Romeo and Juliet's C Public-Key Algorithm Implementation\n");
    gen_keys();
    int m = 42; // Message to be encrypted
    encrypt(m, E, N);
    decrypt(m, D, N);
    return 0;
}