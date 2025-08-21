//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Function to display memory usage information
void display_memory_usage(int size, int used) {
    printf("My love, our memory usage is:\n");
    printf("Size: %d\n", size);
    printf("Used: %d\n", used);
    printf("\n");
}

// Function to initialize memory
void init_memory(int *memory, int size) {
    for (int i = 0; i < size; i++) {
        memory[i] = -1;
    }
}

// Function to allocate memory
int allocate_memory(int *memory, int size, int *used) {
    for (int i = 0; i < size; i++) {
        if (memory[i] == -1) {
            memory[i] = 0;
            (*used)++;
            return i;
        }
    }
    return -1;
}

// Function to free memory
void free_memory(int *memory, int size, int index) {
    memory[index] = -1;
}

int main() {
    int memory[MAX_SIZE];
    int used = 0;
    int choice;
    int size = 0;

    // Initialize memory
    init_memory(memory, MAX_SIZE);

    // Display initial memory usage
    display_memory_usage(MAX_SIZE, used);

    do {
        printf("My love, what would you like to do?\n");
        printf("1. Allocate memory\n");
        printf("2. Free memory\n");
        printf("3. Display memory usage\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter the size of memory to allocate: ");
            scanf("%d", &size);
            int index = allocate_memory(memory, size, &used);
            if (index!= -1) {
                printf("Memory allocated at index %d\n", index);
            } else {
                printf("No memory available\n");
            }
            break;
        case 2:
            printf("Enter the index of memory to free: ");
            scanf("%d", &index);
            free_memory(memory, MAX_SIZE, index);
            used--;
            printf("Memory freed at index %d\n", index);
            break;
        case 3:
            display_memory_usage(MAX_SIZE, used);
            break;
        case 4:
            printf("Farewell, my love.\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}