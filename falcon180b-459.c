//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 50

typedef struct {
    int pid;
    char name[16];
    int priority;
    int state;
    int ram_usage;
} process;

process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char* name, int priority, int state, int ram_usage) {
    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].name, name, 16);
    processes[num_processes].priority = priority;
    processes[num_processes].state = state;
    processes[num_processes].ram_usage = ram_usage;
    num_processes++;
}

void update_process(int pid, int ram_usage) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].ram_usage = ram_usage;
            break;
        }
    }
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], (num_processes - i - 1) * sizeof(process));
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    int i;
    printf("PID\tName\tPriority\tState\tRAM Usage\n");
    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].priority, processes[i].state, processes[i].ram_usage);
    }
}

int main() {
    add_process(1, "init", 1, 0, 100);
    add_process(2, "shell", 2, 0, 200);
    add_process(3, "editor", 3, 0, 300);
    add_process(4, "browser", 4, 1, 400);
    add_process(5, "music", 5, 2, 500);
    add_process(6, "video", 6, 3, 600);
    add_process(7, "game", 7, 4, 700);

    while (1) {
        printf("Current processes:\n");
        print_processes();
        printf("\n");
        sleep(5);
    }

    return 0;
}