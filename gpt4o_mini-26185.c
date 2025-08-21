//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Function to generate a random prime number
int is_prime(int n) {
    if (n <= 1) return 0; 
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;
    }
    return 1;
}

int generate_random_prime(int lower, int upper) {
    int num;
    while (1) {
        num = rand() % (upper - lower) + lower;
        if (is_prime(num)) {
            return num;
        }
    }
}

int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

int mod_inverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return 1; // will not reach here if m is prime
}

typedef struct {
    int e; // Public exponent
    int n; // Modulus
} PublicKey;

typedef struct {
    int d; // Private exponent
    int n; // Modulus
} PrivateKey;

void generate_keys(PublicKey* pubkey, PrivateKey* privkey) {
    srand(time(0)); // Seed for randomness
    int p = generate_random_prime(50, 100); // Random prime p
    int q = generate_random_prime(50, 100); // Random prime q
    int n = p * q; // Modulus
    int phi = (p - 1) * (q - 1); // Euler's totient

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    int e;
    do {
        e = rand() % (phi - 2) + 2; // Range 2 to phi-1
    } while (gcd(e, phi) != 1);

    // Calculate d
    int d = mod_inverse(e, phi);

    pubkey->e = e;
    pubkey->n = n;
    privkey->d = d;
    privkey->n = n;
}

int encrypt(int plaintext, PublicKey pubkey) {
    long long cipher = 1;
    for (int i = 0; i < pubkey.e; i++) {
        cipher = (cipher * plaintext) % pubkey.n;
    }
    return (int)cipher;
}

int decrypt(int ciphertext, PrivateKey privkey) {
    long long plaintext = 1;
    for (int i = 0; i < privkey.d; i++) {
        plaintext = (plaintext * ciphertext) % privkey.n;
    }
    return (int)plaintext;
}

int main() {
    PublicKey pubkey;
    PrivateKey privkey;

    generate_keys(&pubkey, &privkey);

    printf("Public Key: (e: %d, n: %d)\n", pubkey.e, pubkey.n);
    printf("Private Key: (d: %d, n: %d)\n", privkey.d, privkey.n);

    int plaintext;
    printf("Enter a message (integer) to encrypt: ");
    scanf("%d", &plaintext);

    // Encrypt the message
    int ciphertext = encrypt(plaintext, pubkey);
    printf("Encrypted Message: %d\n", ciphertext);

    // Decrypt the message
    int decrypted_message = decrypt(ciphertext, privkey);
    printf("Decrypted Message: %d\n", decrypted_message);

    return 0;
}