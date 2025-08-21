//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define MAX_SIZE 1024

typedef struct {
    int id;
    char name[32];
} process_t;

int main(int argc, char *argv[]) {
    int num_processes = 3;
    process_t processes[num_processes];
    int i;

    // Initialize the processes
    for (i = 0; i < num_processes; i++) {
        processes[i].id = i;
        sprintf(processes[i].name, "Process %d", i);
    }

    // Create pipes for interprocess communication
    int pipes[num_processes][2];
    for (i = 0; i < num_processes; i++) {
        if (pipe(pipes[i]) == -1) {
            fprintf(stderr, "Pipe creation failed\n");
            exit(1);
        }
    }

    // Fork child processes
    for (i = 0; i < num_processes; i++) {
        if (fork() == 0) {
            // Child process
            close(pipes[i][0]);
            write(pipes[i][1], &processes[i], sizeof(process_t));
            close(pipes[i][1]);
            exit(0);
        }
    }

    // Parent process reads from pipes and prints process info
    for (i = 0; i < num_processes; i++) {
        close(pipes[i][1]);
        process_t process;
        read(pipes[i][0], &process, sizeof(process_t));
        printf("Received process info: ID = %d, Name = %s\n", process.id, process.name);
        close(pipes[i][0]);
    }

    return 0;
}