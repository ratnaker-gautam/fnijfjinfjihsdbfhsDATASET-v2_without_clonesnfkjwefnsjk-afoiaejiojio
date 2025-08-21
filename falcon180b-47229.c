//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1024

// Function to generate prime numbers
int is_prime(int n)
{
    if (n <= 1)
        return 0;

    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0)
            return 0;
    }

    return 1;
}

// Function to generate random number in range [min, max]
int rand_range(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

// Function to generate public and private keys
void generate_keys(int *public_key, int *private_key)
{
    *public_key = rand_range(2, MAX_SIZE - 1);
    *private_key = rand_range(2, MAX_SIZE - 1);

    while (!is_prime(*public_key)) {
        *public_key = rand_range(2, MAX_SIZE - 1);
    }

    while (!is_prime(*private_key)) {
        *private_key = rand_range(2, MAX_SIZE - 1);
    }
}

// Function to encrypt message using public key
void encrypt(int public_key, int message[], int encrypted_message[])
{
    int n = strlen(message);
    for (int i = 0; i < n; i++) {
        encrypted_message[i] = (message[i] * public_key) % MAX_SIZE;
    }
}

// Function to decrypt message using private key
void decrypt(int private_key, int encrypted_message[], int decrypted_message[])
{
    int n = strlen(encrypted_message);
    for (int i = 0; i < n; i++) {
        decrypted_message[i] = (encrypted_message[i] * private_key) % MAX_SIZE;
    }
}

// Function to print message
void print_message(char message[])
{
    printf("%s\n", message);
}

int main()
{
    srand(time(NULL));

    int public_key, private_key;
    generate_keys(&public_key, &private_key);

    char message[] = "Hello, World!";
    int encrypted_message[MAX_SIZE];
    int decrypted_message[MAX_SIZE];

    encrypt(public_key, message, encrypted_message);
    decrypt(private_key, encrypted_message, decrypted_message);

    printf("Public Key: %d\n", public_key);
    printf("Private Key: %d\n", private_key);

    print_message(message);
    print_message(decrypted_message);

    return 0;
}