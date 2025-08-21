//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_processes(process_t processes[], int num_processes) {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <pid_file>\n", argv[0]);
        return 1;
    }

    FILE *pid_file = fopen(argv[1], "r");
    if (pid_file == NULL) {
        printf("Error: could not open pid file.\n");
        return 1;
    }

    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, pid_file)!= NULL) {
        if (num_processes >= MAX_PROCESSES) {
            printf("Error: too many processes.\n");
            fclose(pid_file);
            return 1;
        }

        process_t *process = &processes[num_processes];
        sscanf(line, "%d %s", &process->pid, process->command);
        process->status = -1;
        num_processes++;
    }

    fclose(pid_file);

    for (int i = 0; i < num_processes; i++) {
        int status;
        waitpid(processes[i].pid, &status, WNOHANG);
        processes[i].status = status;
    }

    print_processes(processes, num_processes);

    return 0;
}