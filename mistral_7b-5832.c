//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

#define PIPE_SIZE 1024

void generate_random_number(int *num) {
    *num = rand() % 100 + 1;
}

void calculate_square_root(int num, double *result) {
    *result = sqrt((double)num);
}

int main() {
    int father_child_pipefd[2];
    int random_number;
    double square_root;

    if (pipe(father_child_pipefd) < 0) {
        perror("pipe failed");
        exit(EXIT_FAILURE);
    }

    pid_t child_pid = fork();

    if (child_pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (child_pid > 0) { // Father process
        close(father_child_pipefd[0]);
        generate_random_number(&random_number);
        write(father_child_pipefd[1], &random_number, sizeof(int));
        close(father_child_pipefd[1]);

        wait(NULL); // Wait for child process to finish

        printf("Father process: Random number generated = %d, Square root = %f\n", random_number, square_root);
    } else { // Child process
        close(father_child_pipefd[1]);
        read(father_child_pipefd[0], &random_number, sizeof(int));
        close(father_child_pipefd[0]);

        calculate_square_root(random_number, &square_root);

        printf("Child process: Random number received = %d, Square root = %f\n", random_number, square_root);

        exit(EXIT_SUCCESS);
    }

    return 0;
}