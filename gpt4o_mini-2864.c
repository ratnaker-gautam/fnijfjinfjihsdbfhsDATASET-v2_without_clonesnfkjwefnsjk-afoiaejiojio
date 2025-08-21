//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function prototypes
long long gcd(long long a, long long b);
long long mod_inverse(long long a, long long m);
long long power(long long x, long long y, long long p);
int is_prime(int n);
int generate_prime();
void generate_keypair(long long *public_key, long long *private_key);
long long encrypt(long long plaintext, long long e, long long n);
long long decrypt(long long ciphertext, long long d, long long n);

int main() {
    long long public_key[2], private_key[2];
    long long plaintext, ciphertext, decrypted_text;

    // Generate key pair
    generate_keypair(public_key, private_key);
    printf("Public Key: (e: %lld, n: %lld)\n", public_key[0], public_key[1]);
    printf("Private Key: (d: %lld, n: %lld)\n", private_key[0], private_key[1]);

    // Get plaintext input from user
    printf("Enter a plaintext number to encrypt (0 to 100): ");
    scanf("%lld", &plaintext);

    if (plaintext < 0 || plaintext > 100) {
        printf("Please enter a number between 0 and 100.\n");
        return 1;
    }

    // Encrypt the plaintext
    ciphertext = encrypt(plaintext, public_key[0], public_key[1]);
    printf("Ciphertext: %lld\n", ciphertext);

    // Decrypt the ciphertext
    decrypted_text = decrypt(ciphertext, private_key[0], private_key[1]);
    printf("Decrypted Text: %lld\n", decrypted_text);

    return 0;
}

// Function to compute gcd
long long gcd(long long a, long long b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to find modular inverse using Extended Euclidean Algorithm
long long mod_inverse(long long a, long long m) {
    long long m0 = m, t, q;
    long long x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        q = a / m;
        t = m;

        m = a % m, a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0)
        x1 += m0;

    return x1;
}

// Function to perform modular exponentiation
long long power(long long x, long long y, long long p) {
    long long result = 1;
    x = x % p;

    if (x == 0) return 0;

    while (y > 0) {
        if (y & 1)  // If y is odd
            result = (result * x) % p;
        y = y >> 1;    // y = y / 2
        x = (x * x) % p; // Change x to x^2
    }
    return result;
}

// Check if a number is prime
int is_prime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;

    if (n % 2 == 0 || n % 3 == 0) return 0;

    for (int i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;

    return 1;
}

// Generate a prime number
int generate_prime() {
    int num = rand() % 50 + 50; // generate a number in range 50 to 100
    while (!is_prime(num)) {
        num++;
    }
    return num;
}

// Generate RSA key pair
void generate_keypair(long long *public_key, long long *private_key) {
    srand(time(0)); // Seed for random number generation
    
    int p = generate_prime();
    int q = generate_prime();

    long long n = p * q; 
    long long phi = (p - 1) * (q - 1);

    // Choose e such that 1 < e < phi and gcd(e, phi) = 1
    long long e = 3; 
    while (gcd(e, phi) != 1) {
        e += 2; // Increment by 2 to ensure e remains odd
    }

    // Calculate d (modular multiplicative inverse of e mod phi)
    long long d = mod_inverse(e, phi);

    // Set public and private keys
    public_key[0] = e; 
    public_key[1] = n;
    private_key[0] = d; 
    private_key[1] = n;
}

// Encrypt the plaintext
long long encrypt(long long plaintext, long long e, long long n) {
    return power(plaintext, e, n);
}

// Decrypt the ciphertext
long long decrypt(long long ciphertext, long long d, long long n) {
    return power(ciphertext, d, n);
}