//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 256

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pid;
    int status;
} process_t;

void read_config_file(char *filename, process_t *processes) {
    FILE *config_file = fopen(filename, "r");
    if (config_file == NULL) {
        printf("Error: could not open configuration file\n");
        exit(1);
    }

    int num_processes = 0;
    while (fscanf(config_file, "%s %d", processes[num_processes].command, &processes[num_processes].pid)!= EOF) {
        num_processes++;
    }

    fclose(config_file);
}

void start_processes(process_t *processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].command[0]!= '\0') {
            printf("Starting process %s (PID %d)\n", processes[i].command, processes[i].pid);
            if (fork() == 0) {
                execlp(processes[i].command, processes[i].command, NULL);
                exit(1);
            }
        }
    }
}

void wait_for_processes(process_t *processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].command[0]!= '\0') {
            waitpid(processes[i].pid, &processes[i].status, WUNTRACED);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <configuration_file>\n", argv[0]);
        exit(1);
    }

    process_t processes[MAX_PROCESSES];
    read_config_file(argv[1], processes);

    start_processes(processes);
    wait_for_processes(processes);

    return 0;
}