//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

typedef struct proc_info {
    int pid;
    char *name;
} proc_info;

proc_info *proc_list;
int proc_count = 0;

void sigchld_handler(int signum) {
    int status;
    pid_t pid;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        for (int i = 0; i < proc_count; i++) {
            if (proc_list[i].pid == pid) {
                printf("Process \"%s\" (PID %d) terminated with status %d\n",
                       proc_list[i].name, proc_list[i].pid, status);
                free(proc_list[i].name);
                proc_list[i] = proc_list[proc_count - 1];
                proc_count--;
                break;
            }
        }
    }
}

int main() {
    int max_procs = 100;
    proc_list = malloc(sizeof(proc_info) * max_procs);
    proc_count = 0;

    signal(SIGCHLD, sigchld_handler);

    while (1) {
        char line[1024];
        printf("Enter a command (or \"exit\" to quit): ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        char *argv[16];
        int argc = 0;
        char *token = strtok(line, " \n");
        while (token != NULL && argc < 16) {
            argv[argc++] = token;
            token = strtok(NULL, " \n");
        }

        if (argc == 0) {
            continue;
        } else if (strcmp(argv[0], "exit") == 0) {
            break;
        } else if (strcmp(argv[0], "ps") == 0) {
            printf("PID\tNAME\n");
            for (int i = 0; i < proc_count; i++) {
                printf("%d\t%s\n", proc_list[i].pid, proc_list[i].name);
            }
        } else if (strcmp(argv[0], "kill") == 0) {
            if (argc == 2) {
                pid_t pid = atoi(argv[1]);
                if (kill(pid, SIGTERM) < 0) {
                    perror("kill");
                }
            } else {
                printf("Usage: kill <pid>\n");
            }
        } else {
            pid_t pid = fork();
            if (pid < 0) {
                perror("fork");
            } else if (pid == 0) {
                execvp(argv[0], argv);
                perror("execvp");
                exit(1);
            } else {
                proc_list[proc_count].pid = pid;
                proc_list[proc_count].name = strdup(argv[0]);
                proc_count++;
            }
        }
    }

    for (int i = 0; i < proc_count; i++) {
        free(proc_list[i].name);
    }
    free(proc_list);

    return 0;
}