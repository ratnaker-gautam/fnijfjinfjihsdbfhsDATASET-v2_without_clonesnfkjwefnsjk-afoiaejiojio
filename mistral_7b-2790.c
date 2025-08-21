//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define MAX_PRIMES 1000000
#define BUF_SIZE 1024

bool is_prime(unsigned int n) {
        if (n <= 1) return false;
        if (n == 2) return true;
        if (n % 2 == 0) return false;

        for (unsigned int i = 3; i * i <= n; i += 2) {
                if (n % i == 0)
                        return false;
        }

        return true;
}

void generate_primes(unsigned int limit) {
        unsigned int count = 0;
        unsigned int num = 2;
        FILE *fp;

        fp = fopen("primes.txt", "w");

        if (fp == NULL) {
                perror("Error opening file");
                exit(EXIT_FAILURE);
        }

        while (count < limit) {
                if (is_prime(num)) {
                        fprintf(fp, "%d\n", num);
                        count++;
                }
                num++;
        }

        fclose(fp);
}

int main(int argc, char *argv[]) {
        unsigned int limit;

        if (argc != 2) {
                fprintf(stderr, "Usage: %s <number of primes to generate>\n", argv[0]);
                return EXIT_FAILURE;
        }

        limit = strtoul(argv[1], NULL, 10);

        if (limit > MAX_PRIMES) {
                fprintf(stderr, "Error: Limit too large\n");
                return EXIT_FAILURE;
        }

        generate_primes(limit);

        printf("Generated %d primes and saved to primes.txt\n", limit);

        return EXIT_SUCCESS;
}