//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: statistical
#include <stdio.h>
#include <math.h>
#include <time.h>

int is_prime(int num) {
    int i;
    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int count = 0;
    int num;
    int max_num = 1000000;
    int min_num = 1000;
    int range = max_num - min_num + 1;
    int *primes = (int *)malloc(range * sizeof(int));
    int j = 0;

    srand(time(NULL));

    for (int i = min_num; i <= max_num; i++) {
        if (is_prime(i)) {
            primes[j] = i;
            j++;
        }
    }

    printf("Total number of primes between %d and %d: %d\n", min_num, max_num, j);

    printf("Enter the number of primes you want to generate: ");
    scanf("%d", &num);

    if (num > j) {
        printf("Not enough primes to generate %d numbers.\n", num);
        return 0;
    }

    for (int i = 0; i < num; i++) {
        printf("%d ", primes[i]);
        count++;
    }

    printf("\nTotal number of primes generated: %d\n", count);

    return 0;
}