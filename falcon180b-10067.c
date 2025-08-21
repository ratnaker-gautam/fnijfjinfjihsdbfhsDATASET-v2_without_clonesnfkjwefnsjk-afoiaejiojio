//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <sys/resource.h>

#define MAX_COMMAND_SIZE 1024
#define MAX_PROCESSES 10

typedef struct process_t {
    pid_t pid;
    int priority;
    char command[MAX_COMMAND_SIZE];
} process_t;

void set_priority(int priority) {
    struct rlimit rlim;
    getrlimit(RLIMIT_NICE, &rlim);
    rlim.rlim_cur = priority;
    setrlimit(RLIMIT_NICE, &rlim);
}

int execute_command(char *command) {
    pid_t pid;
    int status;

    if ((pid = fork()) == 0) {
        set_priority(atoi(command));
        execlp("bash", "bash", "-c", command, NULL);
        exit(1);
    } else if (pid < 0) {
        printf("Failed to fork\n");
        return -1;
    } else {
        waitpid(pid, &status, 0);
        return status;
    }
}

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];
    char input_buffer[MAX_COMMAND_SIZE];

    printf("Enter commands (type 'done' when finished):\n");
    while (fgets(input_buffer, MAX_COMMAND_SIZE, stdin)!= NULL) {
        if (strcmp(input_buffer, "done") == 0) {
            break;
        }

        processes[num_processes].pid = 0;
        processes[num_processes].priority = atoi(input_buffer);
        strcpy(processes[num_processes].command, input_buffer);
        num_processes++;
    }

    for (int i = 0; i < num_processes; i++) {
        execute_command(processes[i].command);
    }

    return 0;
}