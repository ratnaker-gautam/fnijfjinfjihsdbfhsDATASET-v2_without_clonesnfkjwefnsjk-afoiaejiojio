//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_PRIME_COUNT 10000
#define BUF_SIZE 256
#define PRIME_FILE "primes.txt"

bool is_prime(unsigned int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;

    if (num % 2 == 0 || num % 3 == 0) return false;

    for (unsigned int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }

    return true;
}

void save_primes_to_file(unsigned int count) {
    FILE *fp;
    char buffer[BUF_SIZE];

    fp = fopen(PRIME_FILE, "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    for (unsigned int i = 0; i < count; i++) {
        unsigned int num = 2 + 2 * rand() / (RAND_MAX / 2);
        if (is_prime(num)) {
            snprintf(buffer, BUF_SIZE, "%u\n", num);
            fputs(buffer, fp);
        }
        if (i % 100 == 0) {
            printf("Saved prime number: %u\n", num);
            fflush(stdout);
        }
    }

    fclose(fp);
    printf("Saved %u prime numbers to file: %s\n", count, PRIME_FILE);
}

int main() {
    unsigned int primes_count = 0;
    srand(time(NULL));

    printf("Generating %u prime numbers using my magical algorithm...\n", MAX_PRIME_COUNT);
    while (primes_count < MAX_PRIME_COUNT) {
        if (is_prime(primes_count)) {
            primes_count++;
        } else {
            sleep(1);
            usleep(rand() % 1000000);
        }
    }

    save_primes_to_file(primes_count);

    return EXIT_SUCCESS;
}