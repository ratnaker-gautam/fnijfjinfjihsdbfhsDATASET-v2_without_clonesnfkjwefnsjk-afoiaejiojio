//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <fcntl.h>

#define MAX_PROCESSES 10
#define MAX_THREADS 5
#define MAX_COMMAND_LEN 80

typedef struct {
    pid_t pid;
    int status;
    char command[MAX_COMMAND_LEN];
} process_t;

process_t process_list[MAX_PROCESSES];
int num_processes = 0;

void *monitor_thread(void *param) {
    int i;
    for (i = 0; i < num_processes; i++) {
        while (waitpid(process_list[i].pid, &process_list[i].status, WNOHANG) == 0) {
            usleep(100000);
        }
        if (WIFEXITED(process_list[i].status)) {
            printf("Process %d exited with status %d\n", process_list[i].pid, WEXITSTATUS(process_list[i].status));
            num_processes--;
            memmove(&process_list[i], &process_list[num_processes], sizeof(process_t));
        }
    }
}

void add_process(pid_t pid, char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Maximum number of processes reached\n");
        return;
    }
    process_list[num_processes].pid = pid;
    strncpy(process_list[num_processes].command, command, MAX_COMMAND_LEN);
    num_processes++;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, monitor_thread, NULL);
    }
    while (1) {
        char command[MAX_COMMAND_LEN];
        printf("Enter command to execute: ");
        fgets(command, MAX_COMMAND_LEN, stdin);
        command[strcspn(command, "\n")] = '\0';
        pid_t pid = fork();
        if (pid == -1) {
            printf("Fork failed\n");
        } else if (pid == 0) {
            execlp(command, command, NULL);
            perror("execlp");
            exit(1);
        } else {
            add_process(pid, command);
        }
    }
    return 0;
}