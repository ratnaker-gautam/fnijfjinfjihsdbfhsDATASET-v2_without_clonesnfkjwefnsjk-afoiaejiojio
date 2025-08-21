//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX 1000

typedef struct {
    int p;
    int q;
    int n;
    int phi;
    int e;
    int d;
} RSAKey;

// Function to generate random prime numbers
int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int generate_prime() {
    int prime;
    do {
        prime = rand() % (MAX - 100) + 100; // generate in range
    } while (!is_prime(prime));
    return prime;
}

// Extended Euclidean algorithm to find GCD and coefficients
int gcd(int a, int b, int *x, int *y) {
    if (a == 0) {
        *x = 0; *y = 1;
        return b;
    }
    int x1, y1; 
    int g = gcd(b % a, a, &x1, &y1);
    *x = y1 - (b / a) * x1;
    *y = x1;
    return g;
}

// Function to find modulo inverse of e with respect to phi
int mod_inverse(int e, int phi) {
    int x, y;
    int g = gcd(e, phi, &x, &y);
    if (g != 1) {
        printf("Inverse doesn't exist\n");
        return 0;
    } else {
        int res = (x % phi + phi) % phi;
        return res;
    }
}

// Function to generate RSA keys
RSAKey generate_RSA_keys() {
    RSAKey key;
    key.p = generate_prime();
    key.q = generate_prime();
    key.n = key.p * key.q;
    key.phi = (key.p - 1) * (key.q - 1);

    // Choosing e
    key.e = 3; // simple choice for e
    while (gcd(key.e, key.phi, NULL, NULL) != 1) {
        key.e += 1;
    }
    
    key.d = mod_inverse(key.e, key.phi);
    return key;
}

// Function to encrypt a number using the public key
int encrypt(int plaintext, RSAKey publicKey) {
    int cipherText = 1;
    for (int i = 0; i < publicKey.e; i++) {
        cipherText = (cipherText * plaintext) % publicKey.n;
    }
    return cipherText;
}

// Function to decrypt a number using the private key
int decrypt(int cipherText, RSAKey privateKey) {
    int plainText = 1;
    for (int i = 0; i < privateKey.d; i++) {
        plainText = (plainText * cipherText) % privateKey.n;
    }
    return plainText;
}

int main() {
    srand(time(0));
    RSAKey myKey = generate_RSA_keys();

    printf("Public Key: (e = %d, n = %d)\n", myKey.e, myKey.n);
    printf("Private Key: (d = %d)\n", myKey.d);
    
    int message;
    printf("Enter a message to encrypt (integer): ");
    scanf("%d", &message);
    
    int encrypted = encrypt(message, myKey);
    printf("Encrypted message: %d\n", encrypted);
    
    int decrypted = decrypt(encrypted, myKey);
    printf("Decrypted message: %d\n", decrypted);

    return 0;
}