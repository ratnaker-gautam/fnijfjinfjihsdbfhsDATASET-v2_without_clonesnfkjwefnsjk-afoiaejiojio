//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_PROCESSES 100

struct process {
    int pid;
    char name[20];
    int status;
};

int main(int argc, char* argv[]) {
    int fd, num_processes = 0;
    char path[20];
    struct process processes[MAX_PROCESSES];

    if (argc!= 2) {
        printf("Usage: %s <process_id>\n", argv[0]);
        exit(1);
    }

    sprintf(path, "/proc/%s/cmdline", argv[1]);
    fd = open(path, O_RDONLY);

    if (fd < 0) {
        printf("Cannot open process %s\n", argv[1]);
        exit(1);
    }

    read(fd, processes[num_processes].name, 20);
    close(fd);
    processes[num_processes].pid = atoi(argv[1]);
    processes[num_processes].status = 1;
    num_processes++;

    while (num_processes > 0) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].status == 1) {
                waitpid(processes[i].pid, &processes[i].status, WUNTRACED);
            }
        }

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].status == 0) {
                printf("Process %s has exited with status %d\n", processes[i].name, processes[i].status);
                num_processes--;
                for (int j = i; j < num_processes; j++) {
                    processes[j] = processes[j + 1];
                }
            }
        }
    }

    return 0;
}