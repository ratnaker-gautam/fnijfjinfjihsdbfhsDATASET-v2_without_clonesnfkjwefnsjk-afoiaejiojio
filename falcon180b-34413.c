//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_PROCESSES 100
#define BUFFER_SIZE 1024

struct process {
    pid_t pid;
    char name[16];
    int status;
};

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];
    char buffer[BUFFER_SIZE];

    printf("System Process Viewer\n");
    printf("---------------------\n");

    FILE *file = fopen("/proc/self/status", "r");
    if (file == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(buffer, BUFFER_SIZE, file)!= NULL) {
        if (strstr(buffer, "Name:")!= NULL) {
            strcpy(processes[num_processes].name, buffer + 6);
            processes[num_processes].pid = getpid();
            processes[num_processes].status = 1;
            num_processes++;
        }
    }

    fclose(file);

    while (1) {
        printf("\nCurrent Processes:\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%d. %s (%d)\n", i + 1, processes[i].name, processes[i].pid);
        }

        printf("\nEnter process number to terminate or type 'q' to quit: ");
        fgets(buffer, BUFFER_SIZE, stdin);

        if (strcmp(buffer, "q") == 0) {
            break;
        }

        int process_number = atoi(buffer) - 1;
        if (process_number >= 0 && process_number < num_processes) {
            if (processes[process_number].status == 1) {
                kill(processes[process_number].pid, SIGTERM);
                processes[process_number].status = 0;
            }
        }
    }

    return 0;
}