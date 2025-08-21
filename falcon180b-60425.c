//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_PROCESSES 1024

typedef struct process {
    int pid;
    char name[16];
    float cpu_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void *monitor_thread(void *arg) {
    while (1) {
        sleep(1);
        for (int i = 0; i < num_processes; i++) {
            char path[64];
            sprintf(path, "/proc/%d/stat", processes[i].pid);
            FILE *file = fopen(path, "r");
            if (file == NULL) {
                processes[i].pid = 0;
                continue;
            }
            int ret = fscanf(file, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %d %d %d %d %d %d %d", &processes[i].cpu_usage, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
            if (ret!= 23) {
                processes[i].pid = 0;
                continue;
            }
            fclose(file);
        }
    }
    return NULL;
}

int main() {
    pthread_t thread;
    pthread_create(&thread, NULL, monitor_thread, NULL);

    while (1) {
        printf("PID\tCPU Usage\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%d\t%.2f%%\n", processes[i].pid, processes[i].cpu_usage);
        }
        printf("\n");
        sleep(1);
    }

    return 0;
}