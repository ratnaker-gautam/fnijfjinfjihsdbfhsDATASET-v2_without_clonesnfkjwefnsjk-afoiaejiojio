//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[20];
    int pid;
    int memory;
} Process;

void add_process(Process *processes, int count, char name[], int pid, int memory) {
    if (count >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strcpy(processes[count].name, name);
    processes[count].pid = pid;
    processes[count].memory = memory;
    count++;
}

void remove_process(Process *processes, int count, int pid) {
    int i;

    for (i = 0; i < count; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i + 1], sizeof(Process) * (count - i - 1));
            count--;
            break;
        }
    }
}

void print_processes(Process *processes, int count) {
    printf("Processes:\n");
    printf("--------------------\n");
    printf("PID | Name | Memory\n");
    printf("--------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%d | %s | %d\n", processes[i].pid, processes[i].name, processes[i].memory);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int count = 0;

    add_process(processes, count, "init", 1, 0);
    add_process(processes, count, "kernel_thread", 2, 0);
    add_process(processes, count, "ksoftirqd/0", 3, 0);
    add_process(processes, count, "kworker/0:0", 4, 0);
    add_process(processes, count, "kworker/u2:1", 5, 0);

    while (1) {
        print_processes(processes, count);

        char input[20];
        scanf("%s", input);

        if (strcmp(input, "add") == 0) {
            char name[20];
            int pid, memory;

            scanf("%s %d %d", name, &pid, &memory);

            add_process(processes, count, name, pid, memory);
        } else if (strcmp(input, "remove") == 0) {
            int pid;

            scanf("%d", &pid);

            remove_process(processes, count, pid);
        }
    }

    return 0;
}