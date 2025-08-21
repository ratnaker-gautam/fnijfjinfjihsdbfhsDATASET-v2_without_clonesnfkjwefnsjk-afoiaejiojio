//Gemma-7B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 2

#define MOD 11

long powmod(long a, long b, long n)
{
    long result = 1;
    long exponent = b;

    while (exponent)
    {
        if (exponent % 2 == 0)
        {
            result *= a;
            result %= n;
            exponent /= 2;
        }
        else
        {
            result *= a;
            result %= n;
            exponent--;
        }
    }

    return result;
}

int main()
{
    long secret_key = 3;
    long public_key = powmod(secret_key, G, MOD);

    long message = 5;
    long encrypted_message = powmod(public_key, message, MOD);

    long verified_message = powmod(secret_key, encrypted_message, MOD);

    if (verified_message == message)
    {
        printf("Message verified!\n");
    }
    else
    {
        printf("Message not verified!\n");
    }

    return 0;
}