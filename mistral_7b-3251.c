//MISTRAL-7B DATASET v1.0 Category: System process viewer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_PROCS 10
#define PROC_NAME_LEN 32

struct proc_info {
    pid_t pid;
    char name[PROC_NAME_LEN];
};

int main(int argc, char **argv) {
    pid_t ppid, wstatus;
    int i, j;
    struct proc_info procs[MAX_PROCS];
    int num_procs = 0;

    if (argc > 1 && strcmp(argv[1], "--help") == 0) {
        printf("Usage: %s [optional]\n", argv[0]);
        exit(0);
    }

    printf("PID  Name\n");
    printf("----  -----\n");

    while ((ppid = waitpid(-1, &wstatus, WNOHANG)) > 0) {
        if (WIFEXITED(wstatus)) {
            num_procs--;
            continue;
        }

        if (num_procs >= MAX_PROCS)
            break;

        snprintf(procs[num_procs].name, PROC_NAME_LEN, "%s", argv[0]);
        procs[num_procs].pid = ppid;
        num_procs++;
    }

    for (i = 0; i < num_procs; i++) {
        if (snprintf(argv[0], PROC_NAME_LEN, "/proc/%d/status", procs[i].pid) < 0) {
            fprintf(stderr, "Failed to get status for PID %d\n", procs[i].pid);
            continue;
        }

        if (access(argv[0], X_OK | R_OK) == -1) {
            fprintf(stderr, "Permission denied for PID %d\n", procs[i].pid);
            continue;
        }

        if (fork() == 0) {
            execl("/bin/cat", "cat", argv[0], NULL);
            perror("Failed to execute cat");
            exit(1);
        }

        wait(&wstatus);
        if (WIFEXITED(wstatus)) {
            fgets(procs[i].name + strlen(argv[0]) + 1, PROC_NAME_LEN - (strlen(argv[0]) + 1), stdin);
            procs[i].name[PROC_NAME_LEN - 1] = '\0';
            fgetc(stdin); // consume newline
        }

        printf("%d  %s\n", procs[i].pid, procs[i].name);
    }

    return 0;
}