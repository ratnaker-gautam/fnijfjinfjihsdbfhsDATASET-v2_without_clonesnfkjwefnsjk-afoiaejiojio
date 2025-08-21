//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 4096
#define MEMORY_UNIT 1024

struct memory_usage {
    unsigned long total;
    unsigned long used;
    unsigned long free;
};

void init_memory_usage(struct memory_usage *usage) {
    usage->total = 0;
    usage->used = 0;
    usage->free = 0;
}

void update_memory_usage(struct memory_usage *usage, unsigned long bytes) {
    usage->total += bytes;
    usage->used += bytes;
    usage->free = usage->total - usage->used;
}

void print_memory_usage(struct memory_usage *usage) {
    printf("Memory Usage:\n");
    printf("Total: %lu bytes\n", usage->total);
    printf("Used: %lu bytes\n", usage->used);
    printf("Free: %lu bytes\n", usage->free);
}

int main(void) {
    struct memory_usage usage;
    int fd;

    // Initialize memory usage structure
    init_memory_usage(&usage);

    // Open /proc/self/pagemap file
    fd = open("/proc/self/pagemap", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    // Read pagemap file to get current memory usage
    char buffer[BUFFER_SIZE];
    size_t bytes_read;
    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        update_memory_usage(&usage, bytes_read);
    }

    // Print current memory usage
    print_memory_usage(&usage);

    // Close pagemap file
    close(fd);

    // Wait for 5 seconds and update memory usage again
    sleep(5);
    update_memory_usage(&usage, 0);
    print_memory_usage(&usage);

    // Wait forever and update memory usage periodically
    while (1) {
        sleep(10);
        update_memory_usage(&usage, 0);
        print_memory_usage(&usage);
    }

    return 0;
}