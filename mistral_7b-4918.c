//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int is_prime(int num) {
    if (num <= 1) return 0;
    if (num <= 3) return 1;
    if (num % 2 == 0 || num % 3 == 0) return 0;

    int i;
    for (i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return 0;
    }

    return 1;
}

int miller_rabin(int num, int iterations) {
    if (num <= 1) return 0;
    if (num % 2 == 0) return (iterations-- > 0);

    int base, i, s;
    for (base = 2; base <= num / 2; base += 2) {
        s = 0;
        for (i = 0; i < iterations; i++) {
            int k = num % base;
            if (k == 0) return (s = 1);
            k = (long long) pow(k, num / base) % num;
            if (k == num - 1 || k == 1) continue;
            s += !!(k % 2);
            if (s == iterations) break;
        }
        if (s == iterations) break;
    }

    return 1;
}

int random_prime() {
    int num, trials = 0;
    while (trials++ < 100) {
        num = rand() % MAX + 1;
        if (miller_rabin(num, 10)) return num;
    }
    fprintf(stderr, "Could not generate a prime number\n");
    exit(1);
}

int main() {
    srand(time(NULL));
    printf("Random prime number between 1 and %d: %d\n", MAX, random_prime());
    return 0;
}