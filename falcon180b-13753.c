//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE 1024
#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    int status;
    char command[MAX_COMMAND_LENGTH];
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    while (num_processes < MAX_PROCESSES) {
        printf("Enter process ID or type 'q' to quit: ");
        char input[MAX_LINE];
        fgets(input, MAX_LINE, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        pid_t pid = atoi(input);
        Process *process = &processes[num_processes];
        process->pid = pid;
        process->status = 0;

        char command[MAX_COMMAND_LENGTH];
        sprintf(command, "/proc/%d/cmdline", pid);

        int fd = open(command, O_RDONLY);
        if (fd == -1) {
            perror("open");
            continue;
        }

        char buffer[MAX_LINE];
        memset(buffer, 0, MAX_LINE);
        read(fd, buffer, MAX_LINE);
        close(fd);

        strncpy(process->command, buffer, MAX_COMMAND_LENGTH - 1);
        num_processes++;
    }

    int status;
    while (1) {
        for (int i = 0; i < num_processes; i++) {
            waitpid(processes[i].pid, &status, WNOHANG);

            if (WIFEXITED(status)) {
                processes[i].status = WEXITSTATUS(status);
            } else if (WIFSIGNALED(status)) {
                processes[i].status = -WTERMSIG(status);
            }
        }

        usleep(100000);
    }

    return 0;
}