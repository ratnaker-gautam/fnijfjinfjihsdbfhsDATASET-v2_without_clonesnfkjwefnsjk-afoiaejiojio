//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void process_list(pid_t pid, char *name) {
    int status;
    int i;
    int c;

    while ((c = getopt(optind, "p:f:", ""))!= -1) {
        switch (c) {
        case 'p':
            pid = atoi(optarg);
            break;
        case 'f':
            name = optarg;
            break;
        default:
            printf("Usage: %s [-p pid] [-f name]\n", name);
            return;
        }
    }

    pid_t ppid;
    pid_t child;
    pid_t next_pid;

    while ((child = waitpid(pid, &status, WNOHANG)) > 0) {
        if (WIFSTOPPED(status)) {
            next_pid = child;
            while ((child = waitpid(pid, &status, 0)) > 0) {
                if (WIFSTOPPED(status)) {
                    printf("%d %s\n", next_pid, name);
                    if (WSTOPSIG(status)!= SIGSTOP) {
                        printf("Signal: %d\n", WSTOPSIG(status));
                    }
                    if (WIFCONTINUED(status)) {
                        printf("Continued\n");
                    }
                    if (WIFSIGNALED(status)) {
                        printf("Signaled\n");
                    }
                    if (WIFEXITED(status)) {
                        printf("Exited\n");
                    }
                } else {
                    printf("%d %s\n", child, name);
                }
                next_pid = child;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    int c;
    int option_index = 0;
    char *name = NULL;

    while ((c = getopt(argc, argv, "p:f:"))!= -1) {
        switch (c) {
        case 'p':
            process_list(atoi(optarg), name);
            break;
        case 'f':
            name = optarg;
            break;
        default:
            printf("Usage: %s [-p pid] [-f name]\n", argv[0]);
            return 1;
        }
    }

    if (name == NULL) {
        name = "Process Name";
    }

    pid_t pid = getpid();
    process_list(pid, name);
    return 0;
}