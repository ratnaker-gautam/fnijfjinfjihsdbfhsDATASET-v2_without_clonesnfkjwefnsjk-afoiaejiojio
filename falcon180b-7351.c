//Falcon-180B DATASET v1.0 Category: System administration ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define BUF_SIZE 1024
#define STACK_SIZE (8*1024*1024)
#define HEAP_SIZE (64*1024*1024)
#define NUM_THREADS 4

typedef struct {
    char *name;
    int pid;
    int status;
} process_t;

void launch_shell(void);
int create_process(char *cmd);
int wait_for_child(int pid);
void print_process_info(process_t *process);

int main(void) {
    launch_shell();
    return 0;
}

void launch_shell(void) {
    char input[BUF_SIZE];
    while (1) {
        printf("> ");
        fgets(input, BUF_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, "exit") == 0) {
            break;
        } else {
            system(input);
        }
    }
}

int create_process(char *cmd) {
    int pid = fork();
    if (pid == -1) {
        printf("Error forking process.\n");
        return -1;
    } else if (pid == 0) {
        execlp(cmd, cmd, NULL);
        printf("Error executing command.\n");
        exit(1);
    } else {
        return pid;
    }
}

int wait_for_child(int pid) {
    int status;
    waitpid(pid, &status, 0);
    return status;
}

void print_process_info(process_t *process) {
    printf("Name: %s\n", process->name);
    printf("PID: %d\n", process->pid);
    printf("Status: %d\n", process->status);
}