//GEMINI-pro DATASET v1.0 Category: System administration ; Style: mind-bending
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

typedef struct {
    int pid;
    char *cmd;
} Process;

#define PS_CMD "ps aux"
#define BUF_SIZE 1024

Process *get_processes() {
    FILE *ps = popen(PS_CMD, "r");
    if (ps == NULL) {
        perror("popen");
        return NULL;
    }
    char buf[BUF_SIZE];
    int num_processes = 0;
    while (fgets(buf, BUF_SIZE, ps) != NULL) {
        num_processes++;
    }
    Process *processes = malloc(sizeof(Process) * num_processes);
    rewind(ps);
    int i = 0;
    while (fgets(buf, BUF_SIZE, ps) != NULL) {
        sscanf(buf, "%d %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %s",
               &processes[i].pid, processes[i].cmd);
        i++;
    }
    pclose(ps);
    return processes;
}

void print_processes(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%5d %s\n", processes[i].pid, processes[i].cmd);
    }
}

int main() {
    Process *processes = get_processes();
    if (processes == NULL) {
        return 1;
    }
    int num_processes = 0;
    while (processes[num_processes].pid != 0) {
        num_processes++;
    }
    print_processes(processes, num_processes);
    free(processes);
    return 0;
}