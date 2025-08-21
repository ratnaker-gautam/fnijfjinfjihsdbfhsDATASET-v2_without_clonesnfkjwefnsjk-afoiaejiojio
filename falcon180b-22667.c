//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 1024
#define PRIME_SIZE 160
#define MAX_NUM (1<<PRIME_SIZE) - 1

typedef struct {
    int num;
    int prime;
} Prime;

int is_prime(int num) {
    int i;
    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int generate_prime(int num) {
    int i;
    for (i = num;!is_prime(i); i++) {
        ;
    }
    return i;
}

int generate_key(int prime) {
    int i;
    for (i = 3; i <= MAX_NUM; i += 2) {
        if ((i % prime)!= 0) {
            return i;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    int prime1 = generate_prime(rand() % (MAX_NUM - 1) + 1);
    int prime2 = generate_prime(rand() % (MAX_NUM - 1) + 1);
    int key1 = generate_key(prime1);
    int key2 = generate_key(prime2);
    printf("Prime 1: %d\n", prime1);
    printf("Prime 2: %d\n", prime2);
    printf("Public Key: %d\n", key1);
    printf("Private Key: %d\n", key2);
    return 0;
}