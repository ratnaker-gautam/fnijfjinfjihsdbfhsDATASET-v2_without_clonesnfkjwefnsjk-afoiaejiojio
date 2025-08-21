//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <signal.h>

#define BUFFER_SIZE 1024
#define MAX_PRIMES 10000
#define FILENAME "primes.txt"

volatile sig_atomic_t running = 1;

void handler(int sig) {
    running = 0;
}

void generate_primes(int start, int end) {
    int i, j, is_prime = 1;
    char buffer[BUFFER_SIZE];

    for (i = start; i <= end && running; i++) {
        for (j = 2; j * j <= i; j++) {
            if (i % j == 0) {
                is_prime = 0;
                break;
            }
        }

        if (is_prime) {
            snprintf(buffer, BUFFER_SIZE, "%d\n", i);
            write(STDOUT_FILENO, buffer, strlen(buffer));
            snprintf(buffer, BUFFER_SIZE, "%d", i);
            int fd = open(FILENAME, O_WRONLY | O_APPEND);
            write(fd, buffer, strlen(buffer));
            close(fd);
        }
    }
}

int main() {
    struct sigaction act;
    act.sa_handler = handler;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;
    sigaction(SIGINT, &act, NULL);

    srand(time(NULL));

    int start = rand() % 100000 + 1;
    int end = start + MAX_PRIMES;

    generate_primes(start, end);

    return 0;
}