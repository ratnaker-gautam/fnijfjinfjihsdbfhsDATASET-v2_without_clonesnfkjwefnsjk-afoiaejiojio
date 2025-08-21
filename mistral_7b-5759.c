//MISTRAL-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: Dennis Ritchie
#define _XOPEN_SOURCE 700
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <time.h>

#define PROCESS_NAME "your_process_name"
#define PROC_DIR "/proc"
#define BUF_SIZE 256

int main(void) {
    pid_t pid;
    char process_name[BUF_SIZE];
    char proc_path[BUF_SIZE];
    char stat_buf[4096];
    struct stat st;
    int fd;
    int status;
    clock_t start, current;
    double elapsed;

    strcpy(process_name, PROCESS_NAME);
    strcat(proc_path, PROC_DIR);
    strcat(proc_path, "/");

    pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) { // Parent process
        start = clock();
        while (1) {
            snprintf(proc_path, BUF_SIZE, "%s/%s/stat", PROC_DIR, process_name);

            if ((fd = open(proc_path, F_OK)) != -1) {
                close(fd);
                printf("%s is running\n", process_name);
            } else {
                printf("%s is not running\n", process_name);
            }

            sleep(5);
        }
    } else { // Child process
        execlp(process_name, process_name, NULL);
        perror("exec failed");
        exit(EXIT_FAILURE);
    }

    waitpid(pid, &status, 0);

    if (WIFEXITED(status)) {
        current = clock();
        elapsed = (double)(current - start) / CLOCKS_PER_SEC;
        printf("%s exited with status %d in %fs\n", process_name, WEXITSTATUS(status), elapsed);
    }

    return EXIT_SUCCESS;
}