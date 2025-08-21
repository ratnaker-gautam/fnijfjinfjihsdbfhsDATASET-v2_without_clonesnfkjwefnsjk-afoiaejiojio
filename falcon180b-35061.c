//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PRIME 1000
#define MAX_NUMBER 1000

int is_prime(int num)
{
    int i;
    for(i=2; i<=sqrt(num); i++)
    {
        if(num%i == 0)
        {
            return 0;
        }
    }
    return 1;
}

int generate_prime(int num)
{
    int i;
    for(i=num+1; i<=MAX_PRIME; i++)
    {
        if(is_prime(i))
        {
            return i;
        }
    }
    return -1;
}

int generate_random_number(int low, int high)
{
    return rand() % (high-low+1) + low;
}

int generate_public_key(int num)
{
    int i;
    for(i=1; i<=MAX_NUMBER; i++)
    {
        if(gcd(i, num) == 1)
        {
            return i;
        }
    }
    return -1;
}

int generate_private_key(int num, int public_key)
{
    int i;
    for(i=1; i<=MAX_NUMBER; i++)
    {
        if(gcd(i, num) == 1 && gcd(i, public_key) == 1)
        {
            return i;
        }
    }
    return -1;
}

int gcd(int a, int b)
{
    if(b == 0)
    {
        return a;
    }
    return gcd(b, a%b);
}

int main()
{
    int num, public_key, private_key;
    num = generate_prime(MAX_PRIME);
    public_key = generate_public_key(num);
    private_key = generate_private_key(num, public_key);
    printf("Public key: %d\n", public_key);
    printf("Private key: %d\n", private_key);
    return 0;
}