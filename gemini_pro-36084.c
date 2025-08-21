//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <dirent.h>
#include <errno.h>

#define MAX_PATH_LEN 1024
#define MAX_CMD_LEN 256

typedef struct process_info {
    pid_t pid;
    char *cmd;
    struct process_info *next;
} process_info_t;

static process_info_t *process_list = NULL;

static void add_process(pid_t pid, const char *cmd) {
    process_info_t *new_process = malloc(sizeof(process_info_t));
    if (!new_process) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    new_process->pid = pid;
    new_process->cmd = strdup(cmd);
    new_process->next = process_list;
    process_list = new_process;
}

static void remove_process(pid_t pid) {
    process_info_t *prev = NULL;
    process_info_t *curr = process_list;

    while (curr) {
        if (curr->pid == pid) {
            if (prev) {
                prev->next = curr->next;
            } else {
                process_list = curr->next;
            }

            free(curr->cmd);
            free(curr);
            return;
        }

        prev = curr;
        curr = curr->next;
    }
}

static void print_process_info(pid_t pid) {
    process_info_t *process = process_list;

    while (process) {
        if (process->pid == pid) {
            printf("PID: %d\n", process->pid);
            printf("CMD: %s\n", process->cmd);
            return;
        }

        process = process->next;
    }
}

static void print_process_list() {
    process_info_t *process = process_list;

    printf("PID\tCMD\n");
    while (process) {
        printf("%d\t%s\n", process->pid, process->cmd);
        process = process->next;
    }
}

static void free_process_list() {
    process_info_t *process = process_list;

    while (process) {
        process_info_t *next = process->next;

        free(process->cmd);
        free(process);

        process = next;
    }
}

static void cleanup() {
    free_process_list();
}

int main(int argc, char **argv) {
    atexit(cleanup);

    char cmd[MAX_CMD_LEN];
    pid_t pid;

    while (1) {
        printf("> ");
        if (!fgets(cmd, MAX_CMD_LEN, stdin)) {
            break;
        }

        if (strncmp(cmd, "exit", 4) == 0) {
            break;
        } else if (strncmp(cmd, "ps", 2) == 0) {
            print_process_list();
        } else if (strncmp(cmd, "pinfo", 5) == 0) {
            pid = atoi(cmd + 6);
            print_process_info(pid);
        } else {
            pid = fork();

            if (pid < 0) {
                perror("fork");
            } else if (pid == 0) {
                char *args[MAX_CMD_LEN / 2];
                char *p = strtok(cmd, " ");

                int i = 0;
                while (p) {
                    args[i++] = p;
                    p = strtok(NULL, " ");
                }

                args[i] = NULL;

                execvp(args[0], args);

                perror("execvp");
                exit(EXIT_FAILURE);
            } else {
                add_process(pid, cmd);
                wait(NULL);
                remove_process(pid);
            }
        }
    }

    return EXIT_SUCCESS;
}