//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <err.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_NUM 1000000
#define BUF_SIZE 1024
#define LINES_IN_FILE 10000
#define SEED 1337

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int is_prime(int num) {
    if (num < 2) return 0;
    if (num % 2 == 0) return num == 2;
    int sqrt_num = sqrt(num);
    for (int i = 3; i <= sqrt_num; i += 2) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int generate_prime(void) {
    int num = 2;
    while (!is_prime(num)) num++;
    return num;
}

int main(void) {
    srand(SEED);
    int primes[MAX_NUM];
    int prime_count = 0;
    int fd;

    fd = open("primes.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) die("Failed to open file for writing");

    clock_t start = clock();

    for (int i = 0; prime_count < MAX_NUM && i < MAX_NUM; i++) {
        int num = generate_prime();
        primes[prime_count++] = num;
        if (prime_count < LINES_IN_FILE) {
            fprintf(stdout, "%d\n", num);
            fprintf(fd, "%d\n", num);
        }
    }

    clock_t end = clock();
    double elapsed_secs = (end - start) / CLOCKS_PER_SEC;
    printf("Generated %d prime numbers in %.2f seconds\n", prime_count, elapsed_secs);

    close(fd);

    return EXIT_SUCCESS;
}