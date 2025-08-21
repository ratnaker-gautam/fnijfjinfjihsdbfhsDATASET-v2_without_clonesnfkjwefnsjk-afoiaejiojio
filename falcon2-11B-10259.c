//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Buffer for storing processes
struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int currentTime;
    int status; // 0 - ready, 1 - running, 2 - waiting
};

struct Process buffer[3];

// Function to print the status of each process
void printStatus(int id, int status) {
    switch (status) {
        case 0:
            printf("%d: ready\n", id);
            break;
        case 1:
            printf("%d: running\n", id);
            break;
        case 2:
            printf("%d: waiting\n", id);
            break;
    }
}

int main() {
    // Allocate buffer for storing processes
    memset(buffer, 0, sizeof(buffer));

    // Initialize processes
    buffer[0].id = 1;
    buffer[0].arrivalTime = 0;
    buffer[0].burstTime = 5;
    buffer[0].currentTime = 0;
    buffer[0].status = 0;

    buffer[1].id = 2;
    buffer[1].arrivalTime = 10;
    buffer[1].burstTime = 8;
    buffer[1].currentTime = 0;
    buffer[1].status = 0;

    buffer[2].id = 3;
    buffer[2].arrivalTime = 15;
    buffer[2].burstTime = 4;
    buffer[2].currentTime = 0;
    buffer[2].status = 0;

    // Simulate Round Robin scheduling algorithm
    for (int i = 0; i < 100; i++) {
        // Iterate over processes
        for (int j = 0; j < 3; j++) {
            int processId = buffer[j].id;

            // Update current time and status
            buffer[j].currentTime += 1;
            buffer[j].status = (buffer[j].status + 1) % 3;

            // Print status
            printStatus(processId, buffer[j].status);
        }
    }

    // Print finished message
    printf("Finished!\n");

    return 0;
}