//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

#define MAX_PROCESSES 1024
#define BUFFER_SIZE 1024

typedef struct {
    pid_t pid;
    char name[BUFFER_SIZE];
    int status;
} Process;

void print_processes(Process *processes, int count) {
    for (int i = 0; i < count; i++) {
        printf("%d %s %d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int get_processes(Process *processes, int count) {
    char path[BUFFER_SIZE];
    snprintf(path, BUFFER_SIZE, "/proc/%d/cmdline", getpid());
    FILE *file = fopen(path, "r");

    if (file == NULL) {
        perror("fopen");
        return -1;
    }

    char line[BUFFER_SIZE];
    fgets(line, BUFFER_SIZE, file);
    fclose(file);

    char *token = strtok(line, " ");
    while (token!= NULL) {
        strncat(processes[0].name, token, BUFFER_SIZE - 1);
        strncat(processes[0].name, " ", BUFFER_SIZE - 1);
        token = strtok(NULL, " ");
    }

    return 0;
}

int main() {
    Process processes[MAX_PROCESSES];
    int count = 0;

    while (count < MAX_PROCESSES) {
        pid_t pid = fork();

        if (pid == 0) {
            get_processes(processes, count);
            exit(0);
        } else if (pid < 0) {
            perror("fork");
            break;
        } else {
            int status;
            waitpid(pid, &status, 0);

            if (WIFEXITED(status)) {
                processes[count].pid = pid;
                processes[count].status = WEXITSTATUS(status);
                count++;
            }
        }
    }

    print_processes(processes, count);

    return 0;
}