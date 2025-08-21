//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: funny
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

void prime_generator(int n) {
    bool is_prime[n + 1];
    memset(is_prime, true, sizeof(bool) * (n + 1));

    for (int p = 2; p * p <= n; p++) {
        if (is_prime[p]) {
            for (int i = p * p; i <= n; i += p)
                is_prime[i] = false;
        }
    }

    printf("Prime numbers up to %d:\n", n);
    for (int i = 2; i <= n; i++)
        if (is_prime[i])
            printf("%d ", i);
    printf("\n");
}

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 100;

    printf("Generating prime numbers for a secret number...\n");
    prime_generator(n);

    int secret_num;
    FILE *fp;

    fp = fopen("secret.txt", "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    secret_num = rand() % n + 1;
    fprintf(fp, "The secret number is: %d\n", secret_num);
    fclose(fp);

    printf("The secret number has been written to secret.txt.\n");
    printf("Good luck trying to guess it, you sneaky monkey!\n");

    return 0;
}