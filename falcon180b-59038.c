//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_LINE_LEN 1024

typedef struct {
    pid_t pid;
    char name[MAX_LINE_LEN];
    int status;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(pid_t pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        fprintf(stderr, "Error: Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].name, name, MAX_LINE_LEN);
    processes[num_processes].status = 0;

    num_processes++;
}

void remove_process(pid_t pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = 1;
            break;
        }
    }
}

void print_processes() {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            printf("%d: %s\n", processes[i].pid, processes[i].name);
        }
    }
}

int main() {
    int i;
    char line[MAX_LINE_LEN];

    signal(SIGINT, SIG_IGN);

    while (fgets(line, MAX_LINE_LEN, stdin)!= NULL) {
        if (strlen(line) == 1 && line[0] == 'q') {
            break;
        }

        add_process(atoi(line), line);
    }

    print_processes();

    while (1) {
        for (i = 0; i < num_processes; i++) {
            if (processes[i].status == 0) {
                waitpid(processes[i].pid, NULL, WNOHANG);

                if (processes[i].status == 0) {
                    remove_process(processes[i].pid);
                }
            }
        }

        print_processes();
        sleep(1);
    }

    return 0;
}