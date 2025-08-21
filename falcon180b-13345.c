//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM 1000000
#define PRIMES_PER_SECOND 100

int main() {
    int primes_per_second = PRIMES_PER_SECOND;
    int num_primes = 0;
    int start_num = 2;
    time_t start_time = time(NULL);

    printf("Prime Number Generator\n");
    printf("=======================\n");
    printf("Generating %d prime numbers per second.\n", primes_per_second);

    while (num_primes < MAX_NUM) {
        int is_prime = 1;
        int num = start_num;

        while (is_prime && num <= MAX_NUM) {
            for (int i = 2; i <= sqrt(num); i++) {
                if (num % i == 0) {
                    is_prime = 0;
                    break;
                }
            }

            if (is_prime) {
                printf("%d\n", num);
                num_primes++;
            }

            num++;
        }

        if (num_primes < MAX_NUM) {
            int elapsed_time = difftime(time(NULL), start_time);
            int seconds_remaining = (MAX_NUM - num_primes) / primes_per_second;

            printf("Elapsed time: %d seconds.\n", elapsed_time);
            printf("Seconds remaining: %d.\n", seconds_remaining);

            usleep(1000000 / primes_per_second); // sleep for 1 second / primes_per_second
        }
    }

    return 0;
}