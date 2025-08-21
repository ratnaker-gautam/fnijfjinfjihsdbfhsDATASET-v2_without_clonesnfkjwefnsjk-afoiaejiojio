//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LENGTH 1024

enum process_state {
    INIT,
    RUNNING,
    TERMINATED
};

struct process {
    pid_t pid;
    enum process_state state;
    char command[MAX_COMMAND_LENGTH];
};

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];

    while (num_processes < MAX_PROCESSES) {
        printf("Enter a command to execute (or type 'q' to quit): ");
        fflush(stdout);

        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (command[0] == 'q') {
            break;
        }

        processes[num_processes].pid = fork();

        if (processes[num_processes].pid == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (processes[num_processes].pid == 0) {
            processes[num_processes].state = RUNNING;
            execlp(command, command, NULL);
            perror("execlp");
            exit(EXIT_FAILURE);
        } else {
            processes[num_processes].state = INIT;
        }

        num_processes++;
    }

    while (num_processes > 0) {
        int status;
        pid_t pid = waitpid(-1, &status, WNOHANG);

        if (pid <= 0) {
            usleep(100000); // sleep for a short time to reduce CPU usage
        } else {
            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == pid) {
                    if (WIFEXITED(status)) {
                        printf("Process %d (%s) exited with status %d\n", processes[i].pid, processes[i].command, WEXITSTATUS(status));
                    } else if (WIFSIGNALED(status)) {
                        printf("Process %d (%s) terminated by signal %d\n", processes[i].pid, processes[i].command, WTERMSIG(status));
                    } else {
                        printf("Process %d (%s) terminated abnormally\n", processes[i].pid, processes[i].command);
                    }

                    processes[i].state = TERMINATED;
                    num_processes--;
                }
            }
        }
    }

    return 0;
}