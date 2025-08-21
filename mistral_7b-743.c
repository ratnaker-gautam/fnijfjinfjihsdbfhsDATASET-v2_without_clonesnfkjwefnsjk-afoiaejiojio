//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: multivariable
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    int x, y, z;
} prime_point_t;

bool is_prime(int n) {
    if (n <= 1) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    int i = 5;
    int w = 2;

    while (i * i <= n) {
        if (n % i == 0) return false;
        i += w;
        w = 6 - w;
    }

    return true;
}

bool is_prime_point(prime_point_t p) {
    int xy = p.x * p.y;
    int xz = p.x * p.z;
    int yz = p.y * p.z;

    return is_prime(xy + xz - p.x - p.z) &&
           is_prime(xy + yz - p.x - p.y) &&
           is_prime(xy * xz - xy * yz);
}

int main() {
    int limit = 1000;
    prime_point_t *primes = malloc(limit * sizeof(prime_point_t));

    int count = 0;
    for (int x = 1; x <= limit; x++) {
        for (int y = 1; y <= limit; y++) {
            for (int z = 1; z <= limit; z++) {
                prime_point_t p = { x, y, z };
                if (is_prime_point(p)) {
                    primes[count++] = p;
                    if (count == limit) {
                        printf("Found %d prime points in %d\n", limit, limit * limit * limit);
                        free(primes);
                        return 0;
                    }
                }
            }
        }
    }

    free(primes);
    printf("No prime points found within the given limit.\n");
    return 0;
}