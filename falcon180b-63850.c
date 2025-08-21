//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024 * 1024 * 10 // 10 MB

// Function to print the current memory usage
void print_usage(int size)
{
    int mb = size / (1024 * 1024);
    int kb = (size - mb * 1024 * 1024) / (1024);
    int b = size - mb * 1024 * 1024 - kb * 1024;

    printf("Current memory usage: %dMB %dKB %dBytes\n", mb, kb, b);
}

// Function to initialize the memory
void *init_memory(int size)
{
    void *ptr = malloc(size);

    if (ptr == NULL)
    {
        printf("Error: Unable to allocate memory\n");
        exit(1);
    }

    memset(ptr, 0, size);

    return ptr;
}

// Function to monitor the memory usage
void monitor_memory(void *ptr, int size)
{
    int interval = 5; // seconds

    while (1)
    {
        sleep(interval);

        int current_size = malloc_usable_size(ptr);

        if (current_size > size)
        {
            printf("Memory usage exceeded the limit: %dMB %dKB %dBytes\n",
                   (current_size - size) / (1024 * 1024),
                   (current_size - size) / (1024),
                   current_size - size);
        }

        print_usage(current_size);
    }
}

int main()
{
    int size = MAX_SIZE;
    void *ptr = init_memory(size);

    if (ptr == NULL)
    {
        printf("Error: Unable to allocate memory\n");
        return 1;
    }

    printf("Starting memory usage monitor...\n");
    monitor_memory(ptr, size);

    return 0;
}