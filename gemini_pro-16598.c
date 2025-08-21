//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int start;
    int end;
    int *primes;
} generator_params;

int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

void *generate_primes(void *params) {
    generator_params *p = (generator_params *)params;
    int count = 0;
    for (int i = p->start; i <= p->end; i++) {
        if (is_prime(i)) {
            count++;
        }
    }
    int *primes = malloc(count * sizeof(int));
    int index = 0;
    for (int i = p->start; i <= p->end; i++) {
        if (is_prime(i)) {
            primes[index++] = i;
        }
    }
    p->primes = primes;
    return NULL;
}

int main() {
    int start, end;
    printf("Enter the start and end of the range to generate primes: ");
    scanf("%d %d", &start, &end);
    generator_params params = {start, end, NULL};
    pthread_t thread;
    pthread_create(&thread, NULL, generate_primes, &params);
    pthread_join(thread, NULL);
    printf("Primes in the range [%d, %d]:\n", start, end);
    for (int i = 0; i < params.primes[i] != NULL; i++) {
        printf("%d ", params.primes[i]);
    }
    printf("\n");
    free(params.primes);
    return 0;
}