//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <sys/wait.h>

#define PIPE_NAME "randomnums"

void generate_numbers(int fd) {
    int randnum;
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        randnum = rand() % 100 + 1;
        write(fd, &randnum, sizeof(int));
        printf("Parent: Generated number %d\n", randnum);
        sleep(1);
    }

    close(fd);
    wait(NULL);
}

void prime_factorization(int fd) {
    int num, factor;

    while ((read(fd, &num, sizeof(int))) > 0) {
        printf("Child: Processing number %d\n", num);

        for (factor = 2; num % factor != 0; factor++) {
            if (num % factor == 0) {
                write(STDOUT_FILENO, "Child: Factor ", 11);
                write(STDOUT_FILENO, &factor, sizeof(int));
                num /= factor;
            }
        }
    }

    close(fd);
    exit(0);
}

int main() {
    int pipefd[2];

    if (pipe(pipefd) < 0) {
        perror("pipe failed");
        exit(1);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } else if (pid > 0) {
        generate_numbers(pipefd[1]);
    } else {
        prime_factorization(pipefd[0]);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    return 0;
}