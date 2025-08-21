//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long long modInverse(long long a, long long m) {
    long long m0 = m, y = 0, x = 1;
    if (m == 1) return 0;
    while (a > 1) {
        long long q = a / m;
        long long t = m;
        m = a % m;
        a = t;
        t = y;
        y = x - q * y;
        x = t;
    }
    if (x < 0) x += m0;
    return x;
}

long long power(long long x, long long y, long long p) {
    long long res = 1; 
    x = x % p; 
    while (y > 0) {
        if (y & 1) 
            res = (res * x) % p; 
        y = y >> 1; 
        x = (x * x) % p; 
    }
    return res; 
}

void generateKeys(long long *e, long long *d, long long *n) {
    long long p = 61; // Normally, we'd want random primes, fix for simplicity
    long long q = 53;
    *n = p * q;
    long long phi = (p - 1) * (q - 1);
   
    *e = 17; // A common choice for e
    while (gcd(*e, phi) != 1)
        (*e)++;
   
    *d = modInverse(*e, phi);
}

long long encrypt(long long plaintext, long long e, long long n) {
    return power(plaintext, e, n);
}

long long decrypt(long long ciphertext, long long d, long long n) {
    return power(ciphertext, d, n);
}

void getTextFromFilename(char* filename, long long *data) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file!");
        exit(EXIT_FAILURE);
    }
    fscanf(file, "%lld", data);
    fclose(file);
}

void saveTextToFile(char* filename, long long data) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open file!");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "%lld", data);
    fclose(file);
}

int main() {
    long long e, d, n;
    generateKeys(&e, &d, &n);
    
    printf("Public Key: (e: %lld, n: %lld)\n", e, n);
    printf("Private Key: (d: %lld)\n", d);

    long long plaintext;
    printf("Enter a number to encrypt (it should be less than %lld): ", n);
    scanf("%lld", &plaintext);

    // Encrypt the plaintext
    long long ciphertext = encrypt(plaintext, e, n); 
    printf("Encrypted message: %lld\n", ciphertext);

    // Simulate saving to file and loading from it
    char *filename = "message.txt";
    saveTextToFile(filename, ciphertext);
    
    long long loaded_ciphertext;
    getTextFromFilename(filename, &loaded_ciphertext);
    printf("Loaded ciphertext from file: %lld\n", loaded_ciphertext);

    // Decrypt the ciphertext
    long long decryptedtext = decrypt(loaded_ciphertext, d, n);
    printf("Decrypted message: %lld\n", decryptedtext);

    return 0;
}