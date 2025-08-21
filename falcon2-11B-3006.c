//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

void kill_child(int pid) {
    if (kill(pid, SIGKILL) == -1) {
        printf("Could not kill child process with pid %d\n", pid);
    }
}

void fork_and_wait(int child_pid) {
    int status;
    pid_t parent_pid = getpid();
    if (waitpid(child_pid, &status, 0) == -1) {
        printf("Error waiting for child process with pid %d\n", child_pid);
    }
    else {
        if (WIFEXITED(status)) {
            printf("Child process with pid %d exited with status %d\n", child_pid, WEXITSTATUS(status));
        }
        else if (WIFSIGNALED(status)) {
            printf("Child process with pid %d was terminated by signal %d\n", child_pid, WTERMSIG(status));
        }
        else {
            printf("Unknown child process status\n");
        }
    }
    kill_child(child_pid);
}

void fork_and_exec(char* command) {
    int child_pid;
    if ((child_pid = fork()) == 0) {
        if (execvp(command, &command) == -1) {
            printf("Could not execute command '%s'\n", command);
            exit(1);
        }
    }
    else {
        fork_and_wait(child_pid);
    }
}

int main() {
    if (fork() == 0) {
        fork_and_exec("ls");
    }
    else {
        fork_and_wait(getpid());
    }
    return 0;
}