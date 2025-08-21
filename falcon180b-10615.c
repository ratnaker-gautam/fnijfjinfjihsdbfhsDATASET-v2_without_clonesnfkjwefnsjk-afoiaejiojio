//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROCESSES 1000
#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS_LENGTH 1024

struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    char args[MAX_ARGS_LENGTH];
    int status;
    int ppid;
    int exit_code;
};

void print_processes(struct process *processes, int num_processes) {
    printf("Process ID\tCommand\tPPID\tStatus\tExit Code\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%d\t%d\n", processes[i].pid, processes[i].command, processes[i].ppid, processes[i].status, processes[i].exit_code);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;
    char command[MAX_COMMAND_LENGTH];
    char args[MAX_ARGS_LENGTH];
    char buffer[1024];
    FILE *fp;
    int i;

    // Open /proc/ directory
    fp = fopen("/proc", "r");
    if (fp == NULL) {
        printf("Error opening /proc directory.\n");
        return 1;
    }

    // Read all PID directories
    while (fgets(buffer, sizeof(buffer), fp)!= NULL) {
        if (isdigit(buffer[0])) {
            // Extract PID from directory name
            int pid = atoi(buffer);

            // Open PID directory
            char pid_dir[20];
            sprintf(pid_dir, "/proc/%d", pid);
            fp = fopen(pid_dir, "r");
            if (fp == NULL) {
                printf("Error opening PID directory.\n");
                continue;
            }

            // Read command line and arguments
            if (fgets(buffer, sizeof(buffer), fp)!= NULL) {
                sscanf(buffer, "%s %s", command, args);

                // Extract process information
                strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH - 1);
                strncpy(processes[num_processes].args, args, MAX_ARGS_LENGTH - 1);
                processes[num_processes].pid = pid;
                processes[num_processes].ppid = atoi(fgets(buffer, sizeof(buffer), fp));
                processes[num_processes].status = atoi(fgets(buffer, sizeof(buffer), fp));
                processes[num_processes].exit_code = atoi(fgets(buffer, sizeof(buffer), fp));

                num_processes++;
            }

            fclose(fp);
        }
    }

    fclose(fp);

    // Print process information
    print_processes(processes, num_processes);

    return 0;
}