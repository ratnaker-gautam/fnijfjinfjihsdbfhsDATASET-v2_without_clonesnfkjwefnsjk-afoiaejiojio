//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t processes[], int count) {
    printf("PID\tCommand\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int count = 0;

    while (count < MAX_PROCESSES) {
        processes[count].pid = fork();

        if (processes[count].pid == 0) {
            // Child process
            execlp("ps", "ps", "-ef", NULL);
            exit(0);
        } else if (processes[count].pid == -1) {
            // Error forking
            perror("fork");
            exit(1);
        } else {
            // Parent process
            int status;
            waitpid(processes[count].pid, &status, WUNTRACED);

            if (WIFEXITED(status)) {
                // Child process exited normally
                processes[count].pid = 0;
            } else if (WIFSIGNALED(status)) {
                // Child process terminated by signal
                processes[count].pid = -1;
            }
        }

        count++;
    }

    print_processes(processes, count);

    return 0;
}