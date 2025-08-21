//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[20];
    int status;
} Process;

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        int pid = fork();

        if (pid == 0) {
            // Child process
            execlp("sleep", "sleep", "10", NULL);
            exit(1);
        } else if (pid < 0) {
            // Fork failed
            perror("fork");
            exit(1);
        } else {
            // Parent process
            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].name, "Process ", 20);
            processes[num_processes].name[8] = '0' + num_processes;
            processes[num_processes].status = 0;
            num_processes++;
        }
    }

    for (int i = 0; i < num_processes; i++) {
        int status;
        waitpid(processes[i].pid, &status, WUNTRACED);
        processes[i].status = status;
    }

    printf("Process ID\tProcess Name\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }

    return 0;
}