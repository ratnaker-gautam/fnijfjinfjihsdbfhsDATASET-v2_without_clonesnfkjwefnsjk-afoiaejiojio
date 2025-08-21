//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

typedef struct {
    long long n; // modulus
    long long e; // public exponent
    long long d; // private exponent
} RSAKey;

// Function to generate a random prime number
long long generate_prime() {
    long long num;
    int is_prime = 0;
    while(!is_prime) {
        num = rand() % 100 + 50; // generate a number between 50 and 149
        is_prime = 1;
        for(long long i = 2; i <= sqrt(num); i++) {
            if(num % i == 0) {
                is_prime = 0;
                break;
            }
        }
    }
    return num;
}

// Function to calculate GCD (Greatest Common Divisor)
long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function to find modular inverse using Extended Euclidean Algorithm
long long mod_inverse(long long b, long long m) {
    long long m0 = m, t, q;
    long long x0 = 0, x1 = 1;
    if (m == 1) return 0;
    
    while (b > 1) {
        q = b / m; // quotient
        t = m; 
        m = b % m, b = t; 
        t = x0; 
        x0 = x1 - q * x0; 
        x1 = t; 
    }
    
    if (x1 < 0) x1 += m0;
    return x1;
}

// Function to generate RSA keys
RSAKey generate_keys() {
    long long p = generate_prime();
    long long q = generate_prime();
    long long n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    long long e = 3; // Choosing a small prime for public exponent
    while (gcd(e, phi) != 1) {
        e++;
    }
    
    long long d = mod_inverse(e, phi);
    
    RSAKey key;
    key.n = n;
    key.e = e;
    key.d = d;
    return key;
}

// Function to encrypt the message
long long encrypt(long long message, long long e, long long n) {
    long long cipher = 1;
    for(long long i = 0; i < e; i++) {
        cipher = (cipher * message) % n;
    }
    return cipher;
}

// Function to decrypt the message
long long decrypt(long long cipher, long long d, long long n) {
    long long original = 1;
    for(long long i = 0; i < d; i++) {
        original = (original * cipher) % n;
    }
    return original;
}

// Main Function
int main() {
    srand(time(0));
    printf("In the tender light of the moon, let us weave a tale of love and encryption.\n");
    
    RSAKey keys = generate_keys();
    printf("Public Key (n, e): (%lld, %lld)\n", keys.n, keys.e);
    printf("Private Key (d): %lld\n", keys.d);

    long long message;
    printf("Dear heart, please share with me your message (a number): ");
    scanf("%lld", &message);
    
    long long cipher = encrypt(message, keys.e, keys.n);
    printf("With a whisper, I have encapsulated your message: %lld\n", cipher);
    
    long long decrypted_message = decrypt(cipher, keys.d, keys.n);
    printf("And with a lovers' touch, I bring your message back to life: %lld\n", decrypted_message);
    
    if(message == decrypted_message) {
        printf("Our love story stays true and secure.\n");
    } else {
        printf("Alas, a shadow lingers... Our message was lost in the ether.\n");
    }
    
    printf("As the stars twinkle above, know that our secrets are safe amongst these gentle algorithms.\n");
    
    return 0;
}