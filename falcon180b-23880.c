//Falcon-180B DATASET v1.0 Category: System administration ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>
#include <pwd.h>
#include <grp.h>

#define MAX 1000

char *cmd;
char *argv[MAX];
char *envp[MAX];

int main(int argc, char **argv) {
    int i, j, k;
    int status;
    int pid;
    int fd[2];
    char c;
    char *user;
    struct passwd *pwd;
    struct group *grp;

    if (argc < 2) {
        printf("Usage: %s <command>\n", argv[0]);
        exit(1);
    }

    cmd = argv[1];

    /* Fork a child process */
    if ((pid = fork()) < 0) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        /* Child process */
        if (pipe(fd) < 0) {
            perror("pipe");
            exit(1);
        }

        dup2(fd[0], 0);
        close(fd[0]);

        if (execvp(cmd, argv) < 0) {
            perror("execvp");
            exit(1);
        }
    } else {
        /* Parent process */
        close(fd[0]);

        while (read(fd[1], &c, 1) > 0) {
            write(1, &c, 1);
        }

        close(fd[1]);

        waitpid(pid, &status, WUNTRACED);

        if (WIFEXITED(status)) {
            printf("\nChild exited with status %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("\nChild killed by signal %d\n", WTERMSIG(status));
        } else {
            printf("\nChild stopped by signal %d\n", WSTOPSIG(status));
        }

        exit(0);
    }
}