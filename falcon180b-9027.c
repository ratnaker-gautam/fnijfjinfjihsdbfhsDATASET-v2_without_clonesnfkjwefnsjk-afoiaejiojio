//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>

#define MAX_PROCESSES 1000
#define MAX_COMMAND_LENGTH 1024

typedef struct process_info {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_info_t;

int num_processes = 0;
process_info_t processes[MAX_PROCESSES];

void *monitor_processes(void *arg) {
    char proc_file[20];
    sprintf(proc_file, "/proc/%d/cmdline", getpid());

    FILE *file = fopen(proc_file, "r");
    if (file == NULL) {
        printf("Error reading process information.\n");
        exit(1);
    }

    char command[MAX_COMMAND_LENGTH];
    fgets(command, MAX_COMMAND_LENGTH, file);
    fclose(file);

    command[strcspn(command, "\n")] = '\0';
    strcpy(processes[num_processes].command, command);
    processes[num_processes].pid = getpid();
    num_processes++;

    pthread_exit(0);
}

void print_processes() {
    printf("PID\tCOMMAND\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    pthread_t thread_id;

    pthread_create(&thread_id, NULL, monitor_processes, NULL);

    while (1) {
        sleep(1);
        print_processes();
    }

    return 0;
}