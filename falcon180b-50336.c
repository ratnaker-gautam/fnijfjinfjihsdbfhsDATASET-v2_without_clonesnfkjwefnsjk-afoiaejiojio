//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MEGABYTE (1024 * 1024)

int main() {
    int i;
    char *buffer;
    unsigned long long total_ram = 0;
    unsigned long long free_ram = 0;
    unsigned long long used_ram = 0;
    unsigned long long buffer_size = 0;
    unsigned long long allocated_ram = 0;

    printf("Starting RAM usage monitor...\n");

    // Get total RAM size
    system("free -m | grep Mem | awk '{print $2}' > /dev/null");

    // Get free RAM size
    system("free -m | grep Mem | awk '{print $4}' > /dev/null");

    // Get used RAM size
    system("free -m | grep Mem | awk '{print $3}' > /dev/null");

    // Allocate a large buffer to simulate RAM usage
    buffer_size = MEGABYTE;
    buffer = (char *)malloc(buffer_size);

    if (buffer == NULL) {
        printf("Error: Failed to allocate memory.\n");
        return 1;
    }

    printf("Allocated %llu bytes of memory.\n", buffer_size);

    // Simulate RAM usage by writing to the buffer
    for (i = 0; i < buffer_size; i++) {
        buffer[i] = i % 256;
    }

    allocated_ram = buffer_size;
    used_ram = total_ram - free_ram;

    printf("Total RAM: %llu MB\n", total_ram);
    printf("Free RAM: %llu MB\n", free_ram);
    printf("Used RAM: %llu MB\n", used_ram);
    printf("Allocated RAM: %llu MB\n", allocated_ram);

    free(buffer);

    printf("Ending RAM usage monitor...\n");

    return 0;
}