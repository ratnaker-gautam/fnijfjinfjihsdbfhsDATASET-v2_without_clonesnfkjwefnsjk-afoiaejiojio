//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_NAME_LEN 20
#define BUFFER_SIZE 256

typedef struct {
    char name[MAX_NAME_LEN];
    int priority;
    int execution_time; // in milliseconds
} Process;

Process process_list[MAX_PROCESSES];
int process_count = 0;

void add_process(char *name, int priority, int execution_time) {
    if (process_count < MAX_PROCESSES) {
        strncpy(process_list[process_count].name, name, MAX_NAME_LEN);
        process_list[process_count].priority = priority;
        process_list[process_count].execution_time = execution_time;
        process_count++;
    } else {
        printf("Process list is full!\n");
    }
}

int compare_priority(const void *a, const void *b) {
    Process *process_a = (Process *)a;
    Process *process_b = (Process *)b;
    return process_b->priority - process_a->priority;
}

void optimize_boot_sequence() {
    qsort(process_list, process_count, sizeof(Process), compare_priority);
}

void display_processes() {
    printf("Boot Sequence Optimization:\n");
    for (int i = 0; i < process_count; i++) {
        printf("Process: %s, Priority: %d, Execution Time: %d ms\n",
               process_list[i].name, process_list[i].priority, process_list[i].execution_time);
    }
}

void simulate_boot_process() {
    optimize_boot_sequence();
    display_processes();

    for (int i = 0; i < process_count; i++) {
        printf("Starting %s...\n", process_list[i].name);
        // Simulate process execution time
        usleep(process_list[i].execution_time * 1000); // Convert ms to us
        printf("%s finished!\n", process_list[i].name);
    }

    printf("All processes completed!\n");
}

int main() {
    char action[BUFFER_SIZE];
    char name[MAX_NAME_LEN];
    int priority, execution_time;

    // Seed random number generator
    srand(time(NULL));

    // Add sample processes
    add_process("System Check", rand() % 10 + 1, rand() % 200 + 100);
    add_process("Load Drivers", rand() % 10 + 1, rand() % 200 + 100);
    add_process("Initialize Network", rand() % 10 + 1, rand() % 200 + 100);
    add_process("Start Services", rand() % 10 + 1, rand() % 200 + 100);
    add_process("Load User Profile", rand() % 10 + 1, rand() % 200 + 100);

    // Main loop
    while (1) {
        printf("\nEnter 'run' to simulate boot process or 'exit' to quit: ");
        fgets(action, BUFFER_SIZE, stdin);
        action[strcspn(action, "\n")] = 0; // Remove newline

        if (strcmp(action, "run") == 0) {
            simulate_boot_process();
        } else if (strcmp(action, "exit") == 0) {
            printf("Exiting optimizer...\n");
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }
    }

    return 0;
}