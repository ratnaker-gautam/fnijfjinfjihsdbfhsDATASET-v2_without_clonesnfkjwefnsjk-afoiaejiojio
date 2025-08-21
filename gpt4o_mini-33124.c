//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_PRIME 100
#define OFFSET 50

int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int is_prime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int generate_prime(int min) {
    int prime;
    do {
        prime = rand() % MAX_PRIME + min;
    } while (!is_prime(prime));
    return prime;
}

void generate_keys(int *public_key, int *private_key) {
    int p = generate_prime(OFFSET);
    int q = generate_prime(OFFSET);
    
    int n = p * q;
    int phi = (p - 1) * (q - 1);

    // Select e
    int e;
    do {
        e = rand() % (phi - 2) + 2;
    } while (gcd(e, phi) != 1);

    // Find d
    int d = 0;
    for (int k = 1; ; k++) {
        if ((k * phi + 1) % e == 0) {
            d = (k * phi + 1) / e;
            break;
        }
    }

    public_key[0] = e;
    public_key[1] = n;
    private_key[0] = d;
    private_key[1] = n;
}

int encrypt(int message, int *public_key) {
    int e = public_key[0];
    int n = public_key[1];
    int encrypted = 1;
    for (int i = 0; i < e; i++) {
        encrypted = (encrypted * message) % n;
    }
    return encrypted;
}

int decrypt(int encrypted_message, int *private_key) {
    int d = private_key[0];
    int n = private_key[1];
    int decrypted = 1;
    for (int i = 0; i < d; i++) {
        decrypted = (decrypted * encrypted_message) % n;
    }
    return decrypted;
}

void print_keys(int *public_key, int *private_key) {
    printf("Public Key: (%d, %d)\n", public_key[0], public_key[1]);
    printf("Private Key: (%d, %d)\n", private_key[0], private_key[1]);
}

int main() {
    srand(time(0));
    int public_key[2], private_key[2];

    generate_keys(public_key, private_key);
    print_keys(public_key, private_key);

    int message;
    printf("Enter a message to encrypt (as an integer): ");
    scanf("%d", &message);

    int encrypted_message = encrypt(message, public_key);
    printf("Encrypted Message: %d\n", encrypted_message);

    int decrypted_message = decrypt(encrypted_message, private_key);
    printf("Decrypted Message: %d\n", decrypted_message);

    return 0;
}