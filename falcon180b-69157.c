//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    int process_id;
    char process_name[MAX_PROCESS_NAME_LENGTH];
    int process_status;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int process_id, char *process_name, int process_status) {
    if (num_processes >= MAX_PROCESSES) {
        printf("ERROR: Maximum number of processes reached.\n");
        return;
    }

    num_processes++;
    strcpy(processes[num_processes-1].process_name, process_name);
    processes[num_processes-1].process_id = process_id;
    processes[num_processes-1].process_status = process_status;
}

void remove_process(int process_id) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].process_id == process_id) {
            num_processes--;
            memcpy(&processes[i], &processes[num_processes], sizeof(Process));
            break;
        }
    }
}

void update_process_status(int process_id, int new_status) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].process_id == process_id) {
            processes[i].process_status = new_status;
            break;
        }
    }
}

void display_processes() {
    printf("PROCESS ID | PROCESS NAME | PROCESS STATUS\n");
    printf("-----------------------------------------------------\n");

    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%d | %s | %d\n", processes[i].process_id, processes[i].process_name, processes[i].process_status);
    }
}

int main() {
    add_process(1, "System", 0);
    add_process(2, "Explorer", 1);
    add_process(3, "Firefox", 1);
    add_process(4, "Chrome", 1);

    display_processes();

    remove_process(2);

    display_processes();

    update_process_status(3, 0);

    display_processes();

    return 0;
}