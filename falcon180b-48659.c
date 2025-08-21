//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20
#define MAX_MEMORY 1000000

// Process struct
typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int priority;
    int memory;
} Process;

// Process list struct
typedef struct {
    Process processes[MAX_PROCESSES];
    int num_processes;
} ProcessList;

void initialize_process_list(ProcessList *list) {
    list->num_processes = 0;
}

bool add_process(ProcessList *list, char *name, int priority, int memory) {
    if (list->num_processes >= MAX_PROCESSES) {
        return false;
    }

    strcpy(list->processes[list->num_processes].name, name);
    list->processes[list->num_processes].priority = priority;
    list->processes[list->num_processes].memory = memory;

    list->num_processes++;
    return true;
}

void print_process_list(ProcessList *list) {
    printf("Process List:\n");

    for (int i = 0; i < list->num_processes; i++) {
        printf("Name: %s\n", list->processes[i].name);
        printf("Priority: %d\n", list->processes[i].priority);
        printf("Memory: %d\n\n", list->processes[i].memory);
    }
}

int main() {
    ProcessList process_list;
    initialize_process_list(&process_list);

    add_process(&process_list, "Process A", 1, 100);
    add_process(&process_list, "Process B", 2, 200);
    add_process(&process_list, "Process C", 3, 300);

    print_process_list(&process_list);

    return 0;
}