//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_PROCESSES 5

// Process structure to hold process information
typedef struct {
    int id;
    int bootTime; // Time required to boot the process
} Process;

// Function to generate random boot times
int generateRandomBootTime() {
    return rand() % 5 + 1; // Random time between 1 and 5 seconds
}

// Comparator function for qsort
int compare(const void *a, const void *b) {
    Process *processA = (Process *)a;
    Process *processB = (Process *)b;
    return processA->bootTime - processB->bootTime;
}

// Booting function for a process
void bootProcess(Process process) {
    printf("✨ Booting process %d, which will take %d seconds...\n", process.id, process.bootTime);
    sleep(process.bootTime); // Simulate boot time with sleep
    printf("🎉 Process %d has successfully booted! 🎉\n\n", process.id);
}

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator

    Process processes[NUM_PROCESSES];

    // Generate processes with random boot times
    printf("🛠️ Generating processes...\n");
    for (int i = 0; i < NUM_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].bootTime = generateRandomBootTime();
        printf("Process %d will take %d seconds to boot.\n", processes[i].id, processes[i].bootTime);
    }

    printf("\n🚀 Ordering processes by boot time for optimal startup...\n");
    qsort(processes, NUM_PROCESSES, sizeof(Process), compare);

    printf("\n📊 Boot order decided! Let’s start booting...\n");
    
    // Boot processes in order
    for (int i = 0; i < NUM_PROCESSES; i++) {
        bootProcess(processes[i]);
    }

    printf("✨ All processes have been booted successfully! Enjoy your system! 🎈\n");

    return 0;
}