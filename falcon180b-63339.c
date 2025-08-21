//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: realistic
#include<stdio.h>
#include<math.h>
#define MAX 1000000
#define PI 3.14159265358979323846
#define EPSILON 0.000001

void gen_key(int *p, int *q, int *n, int *phi, int *d, int *e, int *x, int *y)
{
    int i, j;
    for (i = 2; i <= MAX; i++)
    {
        if (is_prime(i))
        {
            for (j = i + 1; j <= MAX; j++)
            {
                if (is_prime(j))
                {
                    *p = i;
                    *q = j;
                    *n = *p * *q;
                    *phi = (*p - 1) * (*q - 1);
                    break;
                }
            }
        }
    }
    if (i == MAX)
    {
        printf("Error: Unable to generate keys.\n");
        exit(0);
    }
    *d = 1;
    while (gcd(*d, *phi)!= 1)
    {
        *d += 2;
    }
    *e = 65537;
    while (gcd(*e, *phi)!= 1)
    {
        *e += 2;
    }
    *x = 0;
    *y = 0;
}

int is_prime(int n)
{
    int i;
    for (i = 2; i <= sqrt(n); i++)
    {
        if (n % i == 0)
        {
            return 0;
        }
    }
    return 1;
}

int gcd(int a, int b)
{
    if (b == 0)
    {
        return a;
    }
    else
    {
        return gcd(b, a % b);
    }
}

int main()
{
    int p, q, n, phi, d, e, x, y;
    gen_key(&p, &q, &n, &phi, &d, &e, &x, &y);
    printf("Public key: (%d, %d)\n", e, n);
    printf("Private key: (%d, %d)\n", d, n);
    return 0;
}