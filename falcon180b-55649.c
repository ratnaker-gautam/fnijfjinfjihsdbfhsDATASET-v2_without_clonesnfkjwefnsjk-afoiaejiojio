//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 101
#define M 1000000007

int gcd(int a, int b) {
    return b == 0? a : gcd(b, a % b);
}

int powmod(int a, int b, int m) {
    int res = 1;
    for (int i = 0; i < b; i++) {
        res = (res * a) % m;
    }
    return res;
}

int inv(int a, int m) {
    return powmod(a, M - 2, m);
}

int main() {
    int p = 23, q = 17, n = p * q, phi = (p - 1) * (q - 1);
    int e = 17, d = inv(e, phi);
    int m = 123456789;
    char* message = "Hello, world!";
    int len = strlen(message);
    int c = 0;
    for (int i = 0; i < len; i++) {
        c = (c * 256 + message[i]) % N;
    }
    int k = powmod(e, -1, phi);
    int x = (c * k) % N;
    int y = (x - 1) / phi;
    int s = (d * y) % phi;
    int signature[2] = {x, s};
    printf("Public key: (%d, %d)\n", e, n);
    printf("Private key: (%d, %d)\n", d, n);
    printf("Signature: (%d, %d)\n", signature[0], signature[1]);
    int is_valid = 1;
    for (int i = 0; i < 2; i++) {
        int temp = powmod(signature[i], e, N);
        if (temp!= (i == 0? c : y)) {
            is_valid = 0;
            break;
        }
    }
    if (is_valid) {
        printf("Message is valid.\n");
    } else {
        printf("Message is not valid.\n");
    }
    return 0;
}