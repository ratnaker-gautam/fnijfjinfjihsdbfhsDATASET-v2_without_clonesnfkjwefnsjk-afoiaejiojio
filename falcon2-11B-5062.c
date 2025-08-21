//Falcon2-11B DATASET v1.0 Category: Disk space analyzer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>

void* monitor_disk_space(void* arg) {
    struct stat st;
    int status = 0;
    char command[100];
    int pid;

    sprintf(command, "df -h");

    pid = fork();
    if (pid == 0) {
        execl("/bin/bash", "bash", "-c", command, NULL);
        exit(0);
    } else if (pid > 0) {
        waitpid(pid, &status, 0);
    }

    while(1) {
        sprintf(command, "df -h");
        pid = fork();
        if (pid == 0) {
            execl("/bin/bash", "bash", "-c", command, NULL);
            exit(0);
        } else if (pid > 0) {
            waitpid(pid, &status, 0);
        }

        if (WIFEXITED(status)) {
            if (WEXITSTATUS(status) == 0) {
                break;
            }
        } else if (WIFSIGNALED(status)) {
            printf("Error: Signal received. Exiting.\n");
            break;
        } else if (WIFSTOPPED(status)) {
            printf("Error: Child process stopped. Exiting.\n");
            break;
        }
    }

    return NULL;
}

int main() {
    pthread_t thread;
    int status;

    pthread_create(&thread, NULL, monitor_disk_space, NULL);

    while(1) {
        sleep(1);
    }

    pthread_join(thread, &status);

    return 0;
}