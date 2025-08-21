//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PIPE_NAME "chef_waiter_pipe"

typedef struct {
    pid_t pid;
    int fd[2];
} process;

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    process chef, waiter;

    if (pipe(chef.fd) < 0 || pipe(waiter.fd) < 0) {
        die("Pipe creation failed");
    }

    if (fork() == 0) { // Child: Chef
        close(chef.fd[0]);
        close(waiter.fd[0]);
        close(STDOUT_FILENO);
        dup2(chef.fd[1], STDOUT_FILENO);
        close(chef.fd[1]);

        printf("Hello, I'm the Chef!\n");
        printf("Preparing a delicious meal...\n");

        char meal[10] = "Spaghetti";
        write(STDOUT_FILENO, meal, strlen(meal) + 1);
        printf("Meal ready! Sending it to Waiter...\n");

        close(STDOUT_FILENO);
        close(chef.fd[1]);
        close(waiter.fd[0]);
        close(waiter.fd[1]);

        exit(EXIT_SUCCESS);
    }

    waitpid(0, NULL, 0); // Parent: Waiter

    close(chef.fd[0]);
    close(chef.fd[1]);

    if (fork() == 0) { // Child: Waiter
        close(waiter.fd[1]);
        close(STDIN_FILENO);
        dup2(waiter.fd[0], STDIN_FILENO);
        close(waiter.fd[0]);

        printf("Hello, I'm the Waiter!\n");
        printf("A delicious meal has arrived! Enjoy.\n");

        char meal[10];
        read(STDIN_FILENO, meal, sizeof(meal));

        printf("Meal consumed: %s\n", meal);

        close(STDIN_FILENO);
        close(waiter.fd[0]);
        close(waiter.fd[1]);

        exit(EXIT_SUCCESS);
    }

    waitpid(0, NULL, 0); // Parent: Cleans up

    close(chef.fd[0]);
    close(chef.fd[1]);
    close(waiter.fd[0]);
    close(waiter.fd[1]);

    exit(EXIT_SUCCESS);
}