//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NUM 1000
#define MAX_CHAR 1000

// Define the function prototypes
void generate_keys(int *private_key, int *public_key);
int encrypt(int message, int public_key);
int decrypt(int encrypted_message, int private_key);

int main() {
    int private_key, public_key;
    int message;
    int encrypted_message;
    int decrypted_message;

    // Generate the keys
    generate_keys(&private_key, &public_key);

    // Get the message from the user
    printf("Enter the message to encrypt: ");
    scanf("%d", &message);

    // Encrypt the message
    encrypted_message = encrypt(message, public_key);

    // Print the encrypted message
    printf("Encrypted message: %d\n", encrypted_message);

    // Decrypt the message
    decrypted_message = decrypt(encrypted_message, private_key);

    // Print the decrypted message
    printf("Decrypted message: %d\n", decrypted_message);

    return 0;
}

// Generate the public and private keys
void generate_keys(int *private_key, int *public_key) {
    // Generate a random prime number
    int prime = rand() % 1000;
    while (prime % 2 == 0) {
        prime = rand() % 1000;
    }

    // Calculate the public key
    *public_key = prime;

    // Calculate the private key
    int e = rand() % 1000;
    while (gcd(e, prime)!= 1) {
        e = rand() % 1000;
    }

    *private_key = e;
}

// Encrypt the message using the public key
int encrypt(int message, int public_key) {
    int encrypted_message = pow(message, public_key);
    return encrypted_message;
}

// Decrypt the message using the private key
int decrypt(int encrypted_message, int private_key) {
    int decrypted_message = pow(encrypted_message, private_key);
    return decrypted_message;
}

// Calculate the greatest common divisor
int gcd(int a, int b) {
    int temp;
    while (b!= 0) {
        temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}