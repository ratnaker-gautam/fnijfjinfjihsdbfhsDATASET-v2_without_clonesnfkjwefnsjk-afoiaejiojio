//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE_LENGTH 1024
#define MAX_PROCESSES 100

typedef struct {
    char name[MAX_LINE_LENGTH];
    int pid;
    int status;
} process_t;

void print_process_list(process_t processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: %s\n", processes[i].pid, processes[i].name);
    }
}

int launch_process(char *command) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    } else if (pid == 0) {
        execlp(command, command, NULL);
        perror("execlp");
        return -1;
    } else {
        return pid;
    }
}

int wait_for_process(int pid) {
    int status;
    waitpid(pid, &status, WUNTRACED);
    return status;
}

int main() {
    char input[MAX_LINE_LENGTH];
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    printf("Welcome to the futuristic System Process Viewer!\n");
    while (1) {
        printf("Enter a command to launch or type 'list' to view processes: ");
        fgets(input, MAX_LINE_LENGTH, stdin);
        if (strcmp(input, "list") == 0) {
            print_process_list(processes, num_processes);
        } else {
            int pid = launch_process(input);
            if (pid!= -1) {
                strcpy(processes[num_processes].name, input);
                processes[num_processes].pid = pid;
                processes[num_processes].status = 0;
                num_processes++;
            }
        }
    }

    return 0;
}