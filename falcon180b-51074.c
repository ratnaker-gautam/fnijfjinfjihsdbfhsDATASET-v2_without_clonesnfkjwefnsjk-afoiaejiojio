//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
    int exit_code;
} Process;

void print_processes(Process processes[], int num_processes) {
    printf("PID\tCommand\tStatus\tExit Code\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%d\n", processes[i].pid, processes[i].command, processes[i].status, processes[i].exit_code);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        printf("Enter a process ID to monitor (or type 'q' to quit): ");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        int pid = atoi(input);

        processes[num_processes].pid = pid;
        strcpy(processes[num_processes].command, "");

        char filename[20];
        sprintf(filename, "/proc/%d/cmdline", pid);

        int fd = open(filename, O_RDONLY);
        if (fd!= -1) {
            char buffer[MAX_COMMAND_LENGTH];
            read(fd, buffer, MAX_COMMAND_LENGTH);
            close(fd);

            processes[num_processes].command[0] = '\0';
            strncat(processes[num_processes].command, buffer, MAX_COMMAND_LENGTH - 1);
        }

        num_processes++;
    }

    while (1) {
        for (int i = 0; i < num_processes; i++) {
            int status;
            waitpid(processes[i].pid, &status, WNOHANG);
            processes[i].status = status;

            if (WIFEXITED(status)) {
                processes[i].exit_code = WEXITSTATUS(status);
            }
        }

        print_processes(processes, num_processes);

        sleep(1);
    }

    return 0;
}