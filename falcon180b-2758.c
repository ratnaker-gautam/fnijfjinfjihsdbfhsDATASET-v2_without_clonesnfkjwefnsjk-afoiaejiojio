//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_MEMORY 1000 // maximum memory to be monitored
#define MEMORY_STEP 10 // memory step to be monitored

int main(void) {
    int memory[MAX_MEMORY]; // memory array to be monitored
    int memory_size = 0; // current memory size

    bool first_run = true; // flag to indicate first run of program

    while (true) {
        system("clear"); // clear console

        printf("RAM Usage Monitor\n");
        printf("--------------------\n");

        if (first_run) {
            first_run = false;
            printf("Initializing memory...\n");
            for (int i = 0; i < MAX_MEMORY; i++) {
                memory[i] = rand() % 100;
            }
            memory_size = MAX_MEMORY;
        }

        printf("Current memory size: %d\n", memory_size);

        for (int i = 0; i < memory_size; i++) {
            printf("%d ", memory[i]);
        }

        printf("\n");

        int choice;
        printf("Enter choice:\n");
        printf("1. Increase memory by %d\n", MEMORY_STEP);
        printf("2. Decrease memory by %d\n", MEMORY_STEP);
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            if (memory_size + MEMORY_STEP <= MAX_MEMORY) {
                memory_size += MEMORY_STEP;
                for (int i = memory_size - MEMORY_STEP; i < memory_size; i++) {
                    memory[i] = rand() % 100;
                }
            } else {
                printf("Cannot increase memory beyond %d\n", MAX_MEMORY);
            }
            break;

        case 2:
            if (memory_size - MEMORY_STEP >= 0) {
                memory_size -= MEMORY_STEP;
                for (int i = memory_size; i < MAX_MEMORY; i++) {
                    memory[i] = 0;
                }
            } else {
                printf("Cannot decrease memory below 0\n");
            }
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice\n");
        }

        printf("\n");
    }

    return 0;
}