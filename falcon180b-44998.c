//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

void print_processes(Process processes[], int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        int pid = fork();

        if (pid == 0) {
            // Child process
            break;
        } else if (pid > 0) {
            // Parent process
            int status;
            waitpid(pid, &status, WUNTRACED);

            char command[MAX_COMMAND_LENGTH];
            sprintf(command, "ps -p %d -o command=", pid);

            FILE *fp = popen(command, "r");
            if (fp!= NULL) {
                fgets(command, MAX_COMMAND_LENGTH, fp);
                pclose(fp);

                processes[num_processes].pid = pid;
                strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH - 1);
                processes[num_processes].command[MAX_COMMAND_LENGTH - 1] = '\0';

                num_processes++;
            }
        } else {
            // Error forking
            perror("fork");
            exit(EXIT_FAILURE);
        }
    }

    print_processes(processes, num_processes);

    return 0;
}