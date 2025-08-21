//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define MAX_LINE_SIZE 1024

typedef struct {
    char name[MAX_LINE_SIZE];
    int pid;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void *process_monitor(void *arg) {
    char line[MAX_LINE_SIZE];
    FILE *proc_file = fopen("/proc/self/task/", "r");

    if (proc_file == NULL) {
        printf("Error: could not open /proc/self/task/\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, proc_file)!= NULL) {
        int pid = atoi(line);
        char path[MAX_LINE_SIZE];
        sprintf(path, "/proc/%d/cmdline", pid);
        FILE *cmd_file = fopen(path, "r");

        if (cmd_file == NULL) {
            continue;
        }

        if (fgets(processes[num_processes].name, MAX_LINE_SIZE, cmd_file)!= NULL) {
            processes[num_processes].pid = pid;
            num_processes++;
        }

        fclose(cmd_file);
    }

    fclose(proc_file);
}

void display_processes() {
    printf("Process ID\tProcess Name\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].name);
    }
}

int main() {
    pthread_t thread;

    if (pthread_create(&thread, NULL, process_monitor, NULL)!= 0) {
        printf("Error: could not create thread\n");
        exit(1);
    }

    sleep(1);
    display_processes();

    return 0;
}