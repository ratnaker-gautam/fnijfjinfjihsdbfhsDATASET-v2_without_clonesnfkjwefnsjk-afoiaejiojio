//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char *name;
    int priority;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

int compare_priority(const void *a, const void *b) {
    process_t *p1 = (process_t *)a;
    process_t *p2 = (process_t *)b;
    return p1->priority - p2->priority;
}

void add_process(int pid, char *name, int priority) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }
    processes[num_processes] = (process_t){
       .pid = pid,
       .name = name,
       .priority = priority
    };
    num_processes++;
}

void print_processes() {
    qsort(processes, num_processes, sizeof(process_t), compare_priority);
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s (priority %d)\n", processes[i].pid, processes[i].name, processes[i].priority);
    }
}

void set_priority(int pid, int priority) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].priority = priority;
            break;
        }
    }
}

int main() {
    add_process(1, "init", 100);
    add_process(2, "kernel_thread", 90);
    add_process(3, "ksoftirqd", 80);
    add_process(4, "kworker", 70);
    add_process(5, "khelper", 60);
    add_process(6, "kthread", 50);
    add_process(7, "kblockd", 40);
    add_process(8, "khubd", 30);
    add_process(9, "kworker/u", 20);
    add_process(10, "kworker/u", 10);

    print_processes();

    set_priority(1, 50);
    set_priority(5, 80);

    print_processes();

    return 0;
}