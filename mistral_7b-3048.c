//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PIPE_SIZE 100

typedef struct {
    int pid;
    char name[10];
} Process;

Process creator(char *name) {
    Process p;
    pid_t pid;

    strcpy(p.name, name);
    pid = fork();

    if (pid == 0) { // child
        printf("%s: Hello, I am the child.\n", p.name);
        close(STDOUT_FILENO);
        dup2(fileno(stdout), STDOUT_FILENO);
        close(STDIN_FILENO);
        dup2(fileno(stdin), STDIN_FILENO);
        close(STDIN_FILENO);
        dup2(fileno(stdin), STDIN_FILENO);
        close(STDIN_FILENO);
        dup2(fileno(stdin), STDIN_FILENO);

        execl("./program2", "program2", NULL);
        perror("execl failed");
        exit(EXIT_FAILURE);
    } else { // parent
        p.pid = pid;
        return p;
    }
}

void sender(Process p, char *message) {
    int fd[2];
    pid_t wpid;

    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(EXIT_FAILURE);
    }

    wpid = p.pid;
    close(fd[0]);

    write(fd[1], message, strlen(message) + 1);
    close(fd[1]);

    waitpid(wpid, NULL, 0);
}

int receiver(Process p) {
    int fd[2];
    char buffer[PIPE_SIZE];
    pid_t rpid;

    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(EXIT_FAILURE);
    }

    rpid = p.pid;
    close(fd[1]);

    waitpid(rpid, NULL, 0);

    read(fd[0], buffer, PIPE_SIZE);
    close(fd[0]);

    printf("%s: Received message: %s\n", p.name, buffer);

    return strlen(buffer);
}

int main() {
    Process p1, p2;
    char message[50] = "Greetings, program2!";
    int len;

    p1 = creator("program1");
    p2 = creator("program2");

    close(STDOUT_FILENO);
    dup2(fileno(stdout), STDOUT_FILENO);
    close(STDIN_FILENO);
    dup2(fileno(stdin), STDIN_FILENO);

    sender(p1, message);
    len = receiver(p2);

    kill(p1.pid, SIGTERM);
    kill(p2.pid, SIGTERM);

    printf("program1: Message length: %d\n", len);

    return EXIT_SUCCESS;
}