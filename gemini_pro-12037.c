//GEMINI-pro DATASET v1.0 Category: System administration ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>

void terminate(char *error) {
    perror(error);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc < 2) terminate("Usage: ./prog command [args...]");

    int pipefd[2];
    if (pipe(pipefd) == -1) terminate("pipe");

    pid_t child_pid = fork();
    if (child_pid == -1) terminate("fork");

    if (child_pid == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        execvp(argv[1], argv + 1);
        terminate("execvp");
    }
    else {
        close(pipefd[1]);

        FILE *f = fdopen(pipefd[0], "r");
        if (f == NULL) terminate("fdopen");

        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), f) != NULL) {
            printf("%s", buffer);
        }
        fclose(f);

        int status;
        waitpid(child_pid, &status, 0);

        if (WIFEXITED(status)) {
            printf("Child process exited with status %d\n", WEXITSTATUS(status));
        }
        else {
            printf("Child process terminated abnormally\n");
        }
    }

    return 0;
}