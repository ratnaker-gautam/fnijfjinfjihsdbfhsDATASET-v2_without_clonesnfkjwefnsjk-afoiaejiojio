//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    int i, j, n, count;
    int is_prime[1000000];
    int prime_count = 0;
    int start_time;
    int end_time;
    double cpu_time_used;

    printf("Prime Number Generator\n");
    printf("------------------------\n");

    srand(time(0));

    for (i = 2; i <= 1000000; i++) {
        is_prime[i] = 1;
    }

    for (i = 2; i <= 1000000; i++) {
        if (is_prime[i]) {
            for (j = i * i; j <= 1000000; j += i) {
                is_prime[j] = 0;
            }
        }
    }

    printf("Prime numbers between 1 and 1000000:\n");
    for (i = 2; i <= 1000000; i++) {
        if (is_prime[i]) {
            printf("%d ", i);
            prime_count++;
        }
    }

    printf("\nNumber of prime numbers: %d\n", prime_count);

    start_time = clock();

    for (i = 0; i < prime_count; i++) {
        n = rand() % prime_count + 2;
        count = 0;
        for (j = 2; j <= n / 2; j++) {
            if (n % j == 0) {
                count++;
                break;
            }
        }
        if (count == 0) {
            printf("%d ", n);
        }
    }

    end_time = clock();
    cpu_time_used = ((double) (end_time - start_time)) / CLOCKS_PER_SEC;

    printf("\nExecution time: %lf seconds\n", cpu_time_used);

    return 0;
}