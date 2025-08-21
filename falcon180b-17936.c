//Falcon-180B DATASET v1.0 Category: System administration ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMANDS 100

typedef struct {
    char name[20];
    int pid;
    int priority;
} process;

typedef struct {
    char name[20];
    int num_processes;
    int total_priority;
} user;

process processes[MAX_PROCESSES];
user users[MAX_PROCESSES];

int num_processes = 0;
int num_users = 0;

void add_process(char name[], int pid, int priority) {
    strcpy(processes[num_processes].name, name);
    processes[num_processes].pid = pid;
    processes[num_processes].priority = priority;
    num_processes++;
}

void add_user(char name[], int num_processes, int total_priority) {
    strcpy(users[num_users].name, name);
    users[num_users].num_processes = num_processes;
    users[num_users].total_priority = total_priority;
    num_users++;
}

int main() {
    add_process("Process 1", 1, 5);
    add_process("Process 2", 2, 3);
    add_process("Process 3", 3, 2);
    add_process("Process 4", 4, 1);

    add_user("User 1", 2, 7);
    add_user("User 2", 3, 6);
    add_user("User 3", 1, 4);

    int i, j;
    for(i=0; i<num_processes; i++) {
        printf("Process %d: %s, PID %d, Priority %d\n", i+1, processes[i].name, processes[i].pid, processes[i].priority);
    }

    for(i=0; i<num_users; i++) {
        printf("User %d: %s, Num Processes %d, Total Priority %d\n", i+1, users[i].name, users[i].num_processes, users[i].total_priority);
    }

    return 0;
}