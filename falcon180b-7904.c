//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define BUFFER_SIZE 1024

typedef struct {
    char name[20];
    int pid;
    int cpu_usage;
    int memory_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void *update_processes(void *arg) {
    while(1) {
        memset(processes, 0, sizeof(processes));
        num_processes = 0;

        FILE *fp;
        char filename[50] = "/proc/self/status";
        fp = fopen(filename, "r");
        if(fp == NULL) {
            printf("Error: Can't open /proc/self/status\n");
            exit(1);
        }

        char line[BUFFER_SIZE];
        while(fgets(line, BUFFER_SIZE, fp)!= NULL) {
            if(strncmp(line, "Name:", 5) == 0) {
                strcpy(processes[num_processes].name, line + 6);
            } else if(strncmp(line, "Pid:", 4) == 0) {
                processes[num_processes].pid = atoi(line + 5);
            } else if(strncmp(line, "CPU%:", 5) == 0) {
                processes[num_processes].cpu_usage = atoi(line + 5);
            } else if(strncmp(line, "MemTotal:", 9) == 0) {
                int j;
                for(j = 0; j < 50; j++) {
                    if(line[j] == ':') {
                        break;
                    }
                }
                int mem_total = atoi(line + j + 1);
                for(j = 0; j < num_processes; j++) {
                    processes[j].memory_usage = (processes[j].memory_usage * mem_total) / 100;
                }
            }
        }
        fclose(fp);

        sleep(1);
    }
    return NULL;
}

void print_processes() {
    printf("+----+----------------+--------+------------+\n");
    printf("| PID |     Name       |   CPU  |   Memory   |\n");
    printf("+----+----------------+--------+------------+\n");
    int i;
    for(i = 0; i < num_processes; i++) {
        printf("| %4d | %-16s | %6d%% | %6d%% |\n", processes[i].pid, processes[i].name, processes[i].cpu_usage, processes[i].memory_usage);
    }
    printf("+----+----------------+--------+------------+\n");
}

int main() {
    int i;
    for(i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = 0;
    }
    num_processes = 0;

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, update_processes, NULL);

    while(1) {
        print_processes();
        sleep(1);
    }

    return 0;
}