//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_MEMORY 1000
#define MAX_PROCESSES 10

typedef struct {
    char name[50];
    int max_memory; 
    int current_memory; 
    float surreal_factor; 
} Process;

Process processes[MAX_PROCESSES];

void sprinkle_memory(Process* p) {
    p->current_memory += (rand() % 20 + 1) * p->surreal_factor;
    if (p->current_memory > p->max_memory) {
        p->current_memory = p->max_memory;
        printf("The memory of '%s' overflows like liquid dreams.\n", p->name);
    }
}

void ascend_memory(Process* p) {
    p->current_memory -= (rand() % 15) * p->surreal_factor;
    if (p->current_memory < 0) {
        p->current_memory = 0;
        printf("The memory of '%s' evaporates into thin air.\n", p->name);
    }
}

void display_memory(Process* p) {
    printf("Process %s: Memory %d/%d (Surreal Factor: %.2f)\n", 
           p->name, p->current_memory, p->max_memory, p->surreal_factor);
}

void initialize_processes() {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        snprintf(processes[i].name, sizeof(processes[i].name), "FuzzyProcess_%d", i + 1);
        processes[i].max_memory = MAX_MEMORY;
        processes[i].current_memory = 0;
        processes[i].surreal_factor = (float)(rand() % 10 + 1) / 10.0;
    }
}

int main() {
    srand(time(NULL));
    initialize_processes();

    while (1) {
        printf("\n=== The Surreal Memory Monitor ===\n");
        
        for (int i = 0; i < MAX_PROCESSES; i++) {
            display_memory(&processes[i]);
            i % 2 == 0 ? sprinkle_memory(&processes[i]) : ascend_memory(&processes[i]);
        }

        sleep(1);
        
        if (rand() % 5 == 0) {
            printf("A meteor of thought passes by, causing a disturbance!\n");
            for (int j = 0; j < MAX_PROCESSES; j++) {
                processes[j].current_memory = rand() % MAX_MEMORY;
                printf("Process %s memory shifts to %d, a twist of fate.\n", processes[j].name, processes[j].current_memory);
            }
        }

        if (rand() % 20 == 0) {
            printf("A portal opens briefly, revealing hidden memories.\n");
            for (int j = 0; j < MAX_PROCESSES; j++) {
                processes[j].surreal_factor += 0.1;
                if (processes[j].surreal_factor > 2.0) {
                    processes[j].surreal_factor = 2.0; // Limit the surreal factor.
                }
                printf("%s now dances with a surreal factor of %.2f.\n", processes[j].name, processes[j].surreal_factor);
            }
        }

        printf("=== The void remains, and yet the memory sings. ===\n");
    }

    return 0;
}