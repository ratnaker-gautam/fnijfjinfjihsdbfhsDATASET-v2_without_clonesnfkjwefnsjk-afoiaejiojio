//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1024
#define PRIME_NUMBER 23

// Function to generate random prime number
int generate_prime()
{
    int num;
    do {
        num = rand() % MAX_SIZE;
    } while (num < 2);

    for (int i = 2; i < num; i++) {
        if (num % i == 0) {
            num = generate_prime();
            break;
        }
    }
    return num;
}

// Function to generate public and private keys
void generate_keys(int *public_key, int *private_key)
{
    *public_key = generate_prime();
    *private_key = generate_prime();
}

// Function to encrypt the message
void encrypt(char *message, int public_key, char *encrypted_message)
{
    int length = strlen(message);
    int power = 1;
    for (int i = 0; i < length; i++) {
        encrypted_message[i] = message[i] ^ (power % public_key);
        power = (power * 2) % public_key;
    }
    encrypted_message[length] = '\0';
}

// Function to decrypt the message
void decrypt(char *encrypted_message, int private_key, char *decrypted_message)
{
    int length = strlen(encrypted_message);
    int power = 1;
    for (int i = 0; i < length; i++) {
        decrypted_message[i] = encrypted_message[i] ^ (power % private_key);
        power = (power * 2) % private_key;
    }
    decrypted_message[length] = '\0';
}

int main()
{
    int public_key, private_key;
    generate_keys(&public_key, &private_key);

    char message[] = "Hello, world!";
    char encrypted_message[MAX_SIZE];
    char decrypted_message[MAX_SIZE];

    encrypt(message, public_key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(encrypted_message, private_key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}