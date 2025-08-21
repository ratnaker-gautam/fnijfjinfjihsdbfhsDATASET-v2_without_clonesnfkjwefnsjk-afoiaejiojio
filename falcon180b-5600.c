//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

//define the maximum value for the prime number
#define MAX_VALUE 100000

//define the structure for the public and private keys
typedef struct {
    int n;
    int e;
    int d;
} key_pair;

//function to generate a prime number
int is_prime(int n) {
    if (n == 2)
        return 1;

    if (n % 2 == 0 || n == 1)
        return 0;

    for (int i = 3; i <= sqrt(n); i += 2) {
        if (n % i == 0)
            return 0;
    }

    return 1;
}

//function to generate the public and private keys
void generate_keys(key_pair *public_key, key_pair *private_key) {
    srand(time(NULL));

    //generate two prime numbers
    int p = rand() % MAX_VALUE + 2;
    int q = rand() % MAX_VALUE + 2;

    //calculate n
    int n = p * q;

    //calculate e
    int e = 65537;

    //calculate d
    int d = (int)pow(e, -1) % (p - 1) * (q - 1);

    public_key->n = n;
    public_key->e = e;
    private_key->d = d;
}

//function to encrypt the message
int encrypt(int m, key_pair *public_key) {
    return (int)pow(m, public_key->e) % public_key->n;
}

//function to decrypt the message
int decrypt(int c, key_pair *private_key) {
    return (int)pow(c, private_key->d) % private_key->n;
}

//main function to test the encryption and decryption
int main() {
    key_pair public_key, private_key;

    generate_keys(&public_key, &private_key);

    int message = 123456;

    int encrypted_message = encrypt(message, &public_key);

    int decrypted_message = decrypt(encrypted_message, &private_key);

    printf("Original message: %d\n", message);
    printf("Encrypted message: %d\n", encrypted_message);
    printf("Decrypted message: %d\n", decrypted_message);

    return 0;
}