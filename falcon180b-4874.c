//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>

#define MAX_SAMPLES 100

// Struct to hold RAM usage information
typedef struct {
    time_t timestamp;
    unsigned long total;
    unsigned long available;
    unsigned long used;
    unsigned long shared;
    unsigned long buffered;
} ram_usage_t;

// Function to get current RAM usage
void get_ram_usage(ram_usage_t *ram_usage) {
    struct sysinfo info;
    sysinfo(&info);

    ram_usage->total = info.totalram;
    ram_usage->available = info.freeram;
    ram_usage->used = ram_usage->total - ram_usage->available;
    ram_usage->shared = info.sharedram;
    ram_usage->buffered = info.bufferram;

    ram_usage->timestamp = time(NULL);
}

// Function to print RAM usage information
void print_ram_usage(ram_usage_t *ram_usage) {
    printf("Timestamp: %s\n", ctime(&ram_usage->timestamp));
    printf("Total RAM: %lu\n", ram_usage->total);
    printf("Available RAM: %lu\n", ram_usage->available);
    printf("Used RAM: %lu\n", ram_usage->used);
    printf("Shared RAM: %lu\n", ram_usage->shared);
    printf("Buffered RAM: %lu\n\n", ram_usage->buffered);
}

// Function to store RAM usage sample in array
void store_ram_usage_sample(ram_usage_t *ram_usage_array, int index, ram_usage_t *ram_usage) {
    if (index >= 0 && index < MAX_SAMPLES) {
        memcpy(&ram_usage_array[index], ram_usage, sizeof(ram_usage_t));
    }
}

// Function to print all stored RAM usage samples
void print_all_ram_usage_samples(ram_usage_t *ram_usage_array, int num_samples) {
    for (int i = 0; i < num_samples; i++) {
        print_ram_usage(&ram_usage_array[i]);
    }
}

int main() {
    ram_usage_t current_ram_usage;
    ram_usage_t ram_usage_array[MAX_SAMPLES];
    int num_samples = 0;

    while (true) {
        get_ram_usage(&current_ram_usage);
        store_ram_usage_sample(ram_usage_array, num_samples, &current_ram_usage);
        num_samples++;

        if (num_samples == MAX_SAMPLES) {
            num_samples = 0;
        }

        sleep(5);
    }

    return 0;
}