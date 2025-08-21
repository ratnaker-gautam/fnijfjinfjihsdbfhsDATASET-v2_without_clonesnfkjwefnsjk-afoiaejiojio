//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to compute (base^exp) % mod using modular exponentiation
long long modular_exponentiation(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1) // If exp is odd
            result = (result * base) % mod;
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod; // Square the base
    }
    return result;
}

// Function to generate a prime number (simple implementation)
int is_prime(int num) {
    if (num <= 1) return 0;
    if (num <= 3) return 1;
    if (num % 2 == 0 || num % 3 == 0) return 0;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0)
            return 0;
    }
    return 1; 
}

int generate_prime() {
    srand(time(NULL));
    int prime;
    do {
        prime = rand() % 100 + 2; // Random number between 2 and 101
    } while (!is_prime(prime));
    return prime;
}

// Function to generate a public-private key pair
void generate_key_pair(long long *public_key, long long *private_key, long long *n) {
    int p = generate_prime();
    int q = generate_prime();
    *n = p * q;

    long long phi = (p - 1) * (q - 1); // Euler's totient
    *public_key = 3; // Select a small prime for public key
    while (*public_key >= phi) { // Public key must be less than phi
        *public_key += 2;
    }
    
    // Compute private key using the Extended Euclidean Algorithm
    long long k = 1;
    while ((k * phi + 1) % *public_key != 0) {
        k++;
    }
    
    *private_key = (k * phi + 1) / *public_key;
}

// Main function to demonstrate the joyful encryption and decryption process
int main() {
    long long public_key, private_key, n;
    generate_key_pair(&public_key, &private_key, &n);
    
    printf("🎉 Public Key: (%lld, %lld)\n", public_key, n);
    printf("🎈 Private Key: %lld\n", private_key);

    char message[100];
    printf("✨ Enter a message to encrypt (numeric only): ");
    fgets(message, sizeof(message), stdin);
    long long message_num = atoll(message);

    // Encrypt the message
    long long encrypted_message = modular_exponentiation(message_num, public_key, n);
    printf("🔒 Encrypted Message: %lld\n", encrypted_message);
    
    // Decrypt the message
    long long decrypted_message = modular_exponentiation(encrypted_message, private_key, n);
    printf("✨ Decrypted Message: %lld\n", decrypted_message);

    // Check if the decrypted message matches the original
    if (message_num == decrypted_message) {
        printf("🎉 Hooray! The decryption is correct! 🎉\n");
    } else {
        printf("😕 Oops! Something went wrong in the decryption process.\n");
    }

    return 0;
}