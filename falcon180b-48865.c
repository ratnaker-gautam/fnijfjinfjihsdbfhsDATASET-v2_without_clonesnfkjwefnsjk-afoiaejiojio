//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 10
#define PRIME 23
#define MOD 100

int isPrime(int n) {
    int i;
    for (i = 2; i*i <= n; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a%b);
}

int inv(int a, int b) {
    int x, y, g;
    g = gcd(a, b);
    x = (a / g) % b;
    y = (b / g) % a;
    return (x < 0)? x + b : x;
}

int main() {
    int i, j, n, e, d, m, k, p, q, phi, g, x, y;
    char message[MAX];
    printf("Enter message: ");
    scanf("%s", message);
    n = strlen(message);
    printf("Enter public key (e, n): ");
    scanf("%d %d", &e, &n);
    printf("Enter private key (d, n): ");
    scanf("%d %d", &d, &n);
    phi = (p-1)*(q-1);
    g = 2;
    while (gcd(g, phi)!= 1) {
        g++;
    }
    x = inv(g, phi);
    y = (e*x) % phi;
    printf("Encryption key: (%d, %d)\n", e, n);
    printf("Decryption key: (%d, %d)\n", d, n);
    for (i = 0; i < n; i++) {
        m = message[i];
        k = (int)pow(m, e) % n;
        printf("%d ", k);
    }
    printf("\n");
    for (i = 0; i < n; i++) {
        k = (int)pow(k, d) % n;
        if (k < 0) {
            k += n;
        }
        printf("%c", k);
    }
    printf("\n");
    return 0;
}