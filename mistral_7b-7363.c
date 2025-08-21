//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: surprised
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX 1000000
#define FILENAME "primes.txt"

bool isPrime(unsigned int n) {
    if (n <= 1)
        return false;
    if (n <= 3)
        return true;

    for (unsigned int i = 2; i * i <= n; i++) {
        if (n % i == 0)
            return false;
    }

    return true;
}

int main() {
    unsigned int i, j, num, count = 0;
    bool prime[MAX + 1];

    memset(prime, true, sizeof(prime));

    printf("Generating prime numbers using a surprising method...\n");
    printf("Get ready for a magical experience!\n");

    sleep(2); // Add some suspense

    for (i = 2; i <= MAX; i++) {
        if (prime[i]) {
            num = i;
            for (j = i + i; j <= MAX; j += i) {
                prime[j] = false;
            }
            count++;
            if (count % 100 == 0) {
                printf("Found prime number: %d\n", num);
                // Write prime number to file
                int fd = open(FILENAME, O_WRONLY | O_CREAT | O_APPEND, 0644);
                if (fd < 0) {
                    perror("Error opening file");
                    exit(EXIT_FAILURE);
                }
                char str[10];
                sprintf(str, "%d\n", num);
                write(fd, str, strlen(str) + 1);
                close(fd);
            }
        }
    }

    printf("%d prime numbers found and saved to %s.\n", count, FILENAME);

    return 0;
}