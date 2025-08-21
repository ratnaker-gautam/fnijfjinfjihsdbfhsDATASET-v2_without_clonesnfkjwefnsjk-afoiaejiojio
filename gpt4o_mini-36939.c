//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

long gcd(long a, long b) {
    while (b != 0) {
        long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long modInverse(long a, long m) {
    long m0 = m, t, q;
    long x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        q = a / m;
        t = m;

        m = a % m;
        a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0)
        x1 += m0;

    return x1;
}

long power(long x, unsigned long y, long p) {
    long res = 1; 
    x = x % p; 
   
    while (y > 0) {
        if (y & 1) 
            res = (res * x) % p;
        y = y >> 1; 
        x = (x * x) % p;
    }
    return res;
}

void generateKeys(long *e, long *d, long *n) {
    long p = 61; // A prime number
    long q = 53; // Another prime number

    *n = p * q; 
    long phi = (p - 1) * (q - 1); 

    *e = 3; 
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    *d = modInverse(*e, phi);
}

long encrypt(long message, long e, long n) {
    return power(message, e, n);
}

long decrypt(long encryptedMessage, long d, long n) {
    return power(encryptedMessage, d, n);
}

int main() {
    long e, d, n;
    
    generateKeys(&e, &d, &n);
    
    printf("Public Key: (e = %ld, n = %ld)\n", e, n);
    printf("Private Key: (d = %ld, n = %ld)\n\n", d, n);

    long message;
    printf("Enter a message (as a number < %ld): ", n);
    scanf("%ld", &message);

    if (message >= n) {
        printf("Message should be less than %ld.\n", n);
        return 1;
    }

    long encryptedMessage = encrypt(message, e, n);
    printf("Encrypted Message: %ld\n", encryptedMessage);

    long decryptedMessage = decrypt(encryptedMessage, d, n);
    printf("Decrypted Message: %ld\n", decryptedMessage);

    return 0;
}