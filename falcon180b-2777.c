//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/wait.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

struct process {
    pid_t pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    float cpu_usage;
};

int main(int argc, char *argv[]) {
    int num_processes = 0;
    struct process *processes = malloc(MAX_PROCESSES * sizeof(struct process));
    if (processes == NULL) {
        printf("Error allocating memory for processes.\n");
        return 1;
    }
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].cpu_usage = 0.0;
    }
    while (1) {
        printf("\n\nCPU Usage Monitor\n");
        printf("===================\n");
        printf("Press 'a' to add a process\n");
        printf("Press 'd' to delete a process\n");
        printf("Press 'u' to update CPU usage\n");
        printf("Press 'q' to quit\n");
        char input[2];
        scanf("%s", input);
        switch (input[0]) {
        case 'a':
            if (num_processes >= MAX_PROCESSES) {
                printf("Maximum number of processes reached.\n");
            } else {
                printf("Enter process name: ");
                scanf("%s", processes[num_processes].name);
                processes[num_processes].pid = fork();
                if (processes[num_processes].pid == 0) {
                    // Child process
                    execvp("./child_process", NULL);
                    exit(1);
                } else if (processes[num_processes].pid < 0) {
                    printf("Error forking process.\n");
                } else {
                    num_processes++;
                }
            }
            break;
        case 'd':
            printf("Enter process ID to delete: ");
            int pid_to_delete;
            scanf("%d", &pid_to_delete);
            int j;
            for (j = 0; j < num_processes; j++) {
                if (processes[j].pid == pid_to_delete) {
                    kill(processes[j].pid, SIGKILL);
                    wait(NULL);
                    processes[j] = processes[num_processes - 1];
                    num_processes--;
                    break;
                }
            }
            break;
        case 'u':
            for (i = 0; i < num_processes; i++) {
                struct rusage usage;
                if (getrusage(RUSAGE_SELF, &usage) == 0) {
                    processes[i].cpu_usage = (float)usage.ru_utime.tv_sec + (float)usage.ru_utime.tv_usec / 1000000.0;
                } else {
                    processes[i].cpu_usage = 0.0;
                }
            }
            break;
        case 'q':
            for (i = 0; i < num_processes; i++) {
                kill(processes[i].pid, SIGKILL);
                wait(NULL);
            }
            free(processes);
            exit(0);
        default:
            printf("Invalid input.\n");
        }
        printf("\n");
        for (i = 0; i < num_processes; i++) {
            printf("%s: %.2f%%\n", processes[i].name, processes[i].cpu_usage);
        }
    }
    return 0;
}