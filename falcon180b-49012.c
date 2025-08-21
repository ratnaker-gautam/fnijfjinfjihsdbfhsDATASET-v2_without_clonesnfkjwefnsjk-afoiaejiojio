//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: distributed
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>

#define MAX_SIZE 1000
#define PRIME 13

void generate_key(int *public_key, int *private_key)
{
    int i;
    int p = PRIME;
    int n = 0;
    int temp = 0;

    *public_key = 0;
    *private_key = 0;

    for(i=0; i<MAX_SIZE; i++)
    {
        temp = rand() % (p-1) + 1;
        if(temp < p)
        {
            *public_key = (*public_key * temp) % p;
            n++;
        }
    }

    *private_key = (*public_key - 1) % p;
}

int encrypt(int public_key, int message)
{
    int encrypted_message = 0;
    int temp = 0;

    temp = message % public_key;
    encrypted_message = (temp * public_key) % MAX_SIZE;

    return encrypted_message;
}

int decrypt(int private_key, int encrypted_message)
{
    int decrypted_message = 0;
    int temp = 0;

    temp = encrypted_message % private_key;
    decrypted_message = (temp * private_key) % MAX_SIZE;

    return decrypted_message;
}

int main()
{
    int public_key, private_key;
    int message;
    int encrypted_message;
    int decrypted_message;

    generate_key(&public_key, &private_key);

    printf("Public Key: %d\n", public_key);
    printf("Private Key: %d\n", private_key);

    printf("Enter message to encrypt: ");
    scanf("%d", &message);

    encrypted_message = encrypt(public_key, message);

    printf("Encrypted message: %d\n", encrypted_message);

    decrypted_message = decrypt(private_key, encrypted_message);

    printf("Decrypted message: %d\n", decrypted_message);

    return 0;
}