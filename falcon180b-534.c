//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <pthread.h>
#include <errno.h>

#define MAX_PROCESSES 1024
#define MAX_THREADS 1024

typedef struct process_t {
    int pid;
    char name[16];
    int num_threads;
    pthread_t threads[MAX_THREADS];
} process_t;

void *monitor_process(void *data) {
    process_t *process = (process_t *) data;
    printf("Monitoring process %s (pid: %d)\n", process->name, process->pid);
    while (1) {
        int status;
        int ret = waitpid(process->pid, &status, WNOHANG);
        if (ret == 0) {
            continue;
        } else if (ret < 0) {
            perror("waitpid");
            return NULL;
        }
        printf("Process %s (pid: %d) exited with status %d\n", process->name, process->pid, status);
        for (int i = 0; i < process->num_threads; i++) {
            if (process->threads[i]!= 0) {
                pthread_join(process->threads[i], NULL);
            }
        }
        return NULL;
    }
}

void add_thread(process_t *process, pthread_t thread) {
    for (int i = 0; i < process->num_threads; i++) {
        if (process->threads[i] == 0) {
            process->threads[i] = thread;
            process->num_threads++;
            return;
        }
    }
}

int main() {
    DIR *dir;
    struct dirent *ent;
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    dir = opendir("/proc");
    if (dir == NULL) {
        perror("opendir");
        return 1;
    }

    while ((ent = readdir(dir))!= NULL) {
        if (ent->d_type == DT_DIR) {
            int pid = atoi(ent->d_name);
            if (num_processes >= MAX_PROCESSES) {
                printf("Maximum number of processes reached\n");
                continue;
            }
            process_t *process = &processes[num_processes];
            process->pid = pid;
            sprintf(process->name, "process_%d", pid);
            num_processes++;
            pthread_t thread;
            pthread_create(&thread, NULL, monitor_process, process);
            add_thread(process, thread);
        }
    }

    closedir(dir);

    while (1) {
        sleep(1);
    }

    return 0;
}