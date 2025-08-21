//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 10
#define PROCESS_NAME_LENGTH 20

typedef struct {
    char name[PROCESS_NAME_LENGTH];
    int pid;
} process_t;

void read_processes(process_t processes[], int num_processes) {
    char path[50] = "/proc/";
    int i;

    for (i = 0; i < num_processes; i++) {
        sprintf(path + strlen(path), "%d", i);
        int fd = open(path, O_RDONLY);
        if (fd!= -1) {
            char command[80];
            int bytes_read = read(fd, command, sizeof(command));
            if (bytes_read > 0) {
                command[bytes_read - 1] = '\0';
                strncpy(processes[i].name, basename(command), PROCESS_NAME_LENGTH - 1);
                processes[i].name[PROCESS_NAME_LENGTH - 1] = '\0';
                processes[i].pid = i;
            }
            close(fd);
        }
    }
}

void kill_process(int pid) {
    char path[50] = "/proc/";
    sprintf(path + strlen(path), "%d", pid);
    remove(path);
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    read_processes(processes, MAX_PROCESSES);

    while (1) {
        printf("\n");
        printf("Enter the name of the process you want to kill: ");
        scanf("%s", processes[num_processes].name);

        int pid = fork();
        if (pid == 0) {
            execlp("ps", "ps", "aux", NULL);
            exit(1);
        } else {
            wait(NULL);
        }

        int found = 0;
        char *token = strtok(processes[num_processes].name, " ");
        while (token!= NULL) {
            if (strcmp(token, "ps") == 0) {
                found = 1;
                break;
            }
            token = strtok(NULL, " ");
        }

        if (found) {
            printf("\n");
            printf("Killing process: %s\n", processes[num_processes].name);
            kill_process(processes[num_processes].pid);
        } else {
            printf("\n");
            printf("Invalid process name.\n");
        }

        num_processes++;
    }

    return 0;
}