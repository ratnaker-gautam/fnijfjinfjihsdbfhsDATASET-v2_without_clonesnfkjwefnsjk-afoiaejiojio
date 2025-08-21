//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

#define MAX_PROCESSES 10
#define BUFFER_SIZE 256

typedef struct {
    int id;
    char name[50];
    int priority;
    int time_to_run;
} Process;

Process process_table[MAX_PROCESSES];
int process_count = 0;

void* run_process(void* arg) {
    Process* p = (Process*)arg;
    printf("Running process: %s with priority %d...\n", p->name, p->priority);
    sleep(p->time_to_run);
    printf("Process %s is finished.\n", p->name);
    return NULL;
}

void add_process(const char* name, int priority, int time_to_run) {
    if (process_count < MAX_PROCESSES) {
        process_table[process_count].id = process_count;
        strncpy(process_table[process_count].name, name, sizeof(process_table[process_count].name) - 1);
        process_table[process_count].priority = priority;
        process_table[process_count].time_to_run = time_to_run;
        process_count++;
    } else {
        printf("Process table full!\n");
    }
}

void print_processes() {
    printf("Current processes:\n");
    for (int i = 0; i < process_count; i++) {
        printf("ID: %d | Name: %s | Priority: %d | Time to run: %d\n",
               process_table[i].id,
               process_table[i].name,
               process_table[i].priority,
               process_table[i].time_to_run);
    }
}

void optimize_processes() {
    for (int i = 0; i < process_count - 1; i++) {
        for (int j = 0; j < process_count - i - 1; j++) {
            if (process_table[j].priority < process_table[j + 1].priority) {
                Process temp = process_table[j];
                process_table[j] = process_table[j + 1];
                process_table[j + 1] = temp;
            }
        }
    }
}

void execute_processes() {
    pthread_t threads[MAX_PROCESSES];

    for (int i = 0; i < process_count; i++) {
        pthread_create(&threads[i], NULL, run_process, (void*)&process_table[i]);
    }

    for (int i = 0; i < process_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    add_process("Bootloader", 3, 2);
    add_process("Kernel", 5, 5);
    add_process("Init", 4, 3);
    add_process("Service1", 2, 4);
    add_process("Service2", 1, 1);

    printf("Before optimization:\n");
    print_processes();

    optimize_processes();
    
    printf("After optimization:\n");
    print_processes();

    printf("Starting processes...\n");
    execute_processes();

    return 0;
}