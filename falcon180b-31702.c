//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[20];
    int pid;
    int cpu_usage;
    int memory_usage;
} Process;

void add_process(Process *processes, int num_processes, char *name, int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            strcpy(processes[i].name, name);
            return;
        }
    }
    strcpy(processes[num_processes].name, name);
    processes[num_processes].pid = pid;
    num_processes++;
}

void update_process_info(Process *processes, int num_processes) {
    FILE *fp;
    char line[100];
    int i;
    for (i = 0; i < num_processes; i++) {
        sprintf(line, "ps -p %d -o %%cpu %%memory", processes[i].pid);
        fp = popen(line, "r");
        if (fp!= NULL) {
            fscanf(fp, "%s %d", line, &processes[i].cpu_usage);
            fscanf(fp, "%s %d", line, &processes[i].memory_usage);
            pclose(fp);
        }
    }
}

void print_process_info(Process *processes, int num_processes) {
    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%-20s %d %d%% %d%%\n", processes[i].name, processes[i].pid, processes[i].cpu_usage, processes[i].memory_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    add_process(processes, num_processes, "System Idle Process", 0);
    add_process(processes, num_processes, "explorer.exe", 1234);
    add_process(processes, num_processes, "chrome.exe", 5678);

    update_process_info(processes, num_processes);

    print_process_info(processes, num_processes);

    return 0;
}