//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000
#define PRIME_NUM 100

int isPrime(int num) {
    if (num <= 1) {
        return 0;
    }
    int i;
    for (i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int generatePrime(int num) {
    int i;
    for (i = num;!isPrime(i); i++) {
        ;
    }
    return i;
}

int main() {
    srand(time(NULL));
    int num1, num2;
    num1 = generatePrime(MAX_NUM) - 1;
    num2 = generatePrime(MAX_NUM) - 1;
    int p = generatePrime(MAX_NUM) - 1, q = generatePrime(MAX_NUM) - 1, n = p * q;
    int phi_n = (p - 1) * (q - 1);
    int e = 65537;
    while (gcd(e, phi_n)!= 1) {
        e++;
    }
    int d = (100 * e) % (phi_n + 1);
    printf("Public key: (%d, %d)\n", e, n);
    printf("Private key: (%d, %d)\n", d, n);
    return 0;
}

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}