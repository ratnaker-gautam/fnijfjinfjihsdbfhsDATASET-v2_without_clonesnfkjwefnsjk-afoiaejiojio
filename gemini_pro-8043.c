//GEMINI-pro DATASET v1.0 Category: System administration ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

#define MAX_CHILDREN 10

typedef struct {
    pid_t pid;
    int status;
} child_t;

static child_t children[MAX_CHILDREN];
static int num_children = 0;

static void add_child(pid_t pid) {
    if (num_children >= MAX_CHILDREN) {
        fprintf(stderr, "Too many children\n");
        exit(1);
    }
    children[num_children].pid = pid;
    children[num_children].status = -1;
    num_children++;
}

static int wait_for_child(pid_t pid) {
    int status, i;
    for (i = 0; i < num_children; i++) {
        if (children[i].pid == pid) {
            waitpid(pid, &status, 0);
            children[i].status = status;
            return status;
        }
    }
    return -1;
}

static void handle_signal(int sig) {
    pid_t pid;
    int status;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        fprintf(stderr, "Child %d exited with status %d\n", pid, status);
        for (int i = 0; i < num_children; i++) {
            if (children[i].pid == pid) {
                children[i].status = status;
                break;
            }
        }
    }
}

int main(int argc, char **argv) {
    int i, status;
    pid_t pid;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s command [args...]\n", argv[0]);
        exit(1);
    }

    // Create a child process
    pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process
        execvp(argv[1], argv + 1);
        perror("execvp");
        exit(1);
    } else {
        // Parent process
        add_child(pid);
        signal(SIGCHLD, handle_signal);
        wait_for_child(pid);
        for (i = 0; i < num_children; i++) {
            status = children[i].status;
            if (status == 0) {
                printf("Child %d exited successfully\n", children[i].pid);
            } else {
                printf("Child %d exited with an error: %d\n", children[i].pid, status);
            }
        }
    }

    return 0;
}