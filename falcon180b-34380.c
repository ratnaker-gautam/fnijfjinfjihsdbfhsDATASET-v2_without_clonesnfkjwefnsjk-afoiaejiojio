//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME 20
#define MAX_COMMAND 100

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME];
    char command[MAX_COMMAND];
    int priority;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

int get_free_slot() {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == 0) {
            return i;
        }
    }
    return -1;
}

void add_process(int pid, char* name, char* command, int priority) {
    int slot = get_free_slot();
    if (slot == -1) {
        printf("Error: No more slots available.\n");
        return;
    }
    processes[slot].pid = pid;
    strncpy(processes[slot].name, name, MAX_PROCESS_NAME);
    strncpy(processes[slot].command, command, MAX_COMMAND);
    processes[slot].priority = priority;
    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == pid) {
            processes[i].pid = 0;
            num_processes--;
            return;
        }
    }
}

int get_process_index(int pid) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == pid) {
            return i;
        }
    }
    return -1;
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s (%s) - Priority: %d\n", processes[i].pid, processes[i].name, processes[i].command, processes[i].priority);
    }
}

int main() {
    srand(time(0));

    add_process(1, "King", "Rule the kingdom", 10);
    add_process(2, "Queen", "Assist the king", 9);
    add_process(3, "Knight", "Protect the kingdom", 8);
    add_process(4, "Bishop", "Pray for the kingdom", 7);
    add_process(5, "Peasant", "Work in the fields", 6);

    print_processes();

    remove_process(3);

    print_processes();

    return 0;
}