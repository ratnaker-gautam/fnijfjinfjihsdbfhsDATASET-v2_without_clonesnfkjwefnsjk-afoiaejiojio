//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate gcd
int gcd(int a, int b)
{
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to calculate modular exponentiation
int power(int base, int exponent, int mod)
{
    int result = 1;
    while (exponent > 0)
    {
        if (exponent % 2 == 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exponent /= 2;
    }
    return result;
}

// Function to generate prime numbers
int is_prime(int n)
{
    if (n <= 1)
        return 0;
    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

// Function to generate public and private keys
void generate_keys(int *public_key, int *private_key, int prime)
{
    // Choose a random number as the private key
    int random = rand() % prime;
    // Calculate the public key using modular exponentiation
    *public_key = power(random, prime - 1, prime);
    // Calculate the private key using modular exponentiation
    *private_key = power(prime - 1, -1, prime);
}

// Function to encrypt a message
void encrypt(int public_key, int message, int prime)
{
    // Encrypt the message using modular exponentiation
    int encrypted_message = power(message, public_key, prime);
    printf("Encrypted message: %d\n", encrypted_message);
}

// Function to decrypt a message
void decrypt(int private_key, int encrypted_message, int prime)
{
    // Decrypt the message using modular exponentiation
    int decrypted_message = power(encrypted_message, private_key, prime);
    printf("Decrypted message: %d\n", decrypted_message);
}

int main()
{
    // Generate prime number
    int prime = 0;
    while (!is_prime(prime))
    {
        prime = rand() % 1000;
    }
    printf("Prime number: %d\n", prime);

    // Generate public and private keys
    int public_key, private_key;
    generate_keys(&public_key, &private_key, prime);

    // Encrypt a message
    int message = 123;
    printf("Message to encrypt: %d\n", message);
    encrypt(public_key, message, prime);

    // Decrypt the encrypted message
    decrypt(private_key, message, prime);

    return 0;
}