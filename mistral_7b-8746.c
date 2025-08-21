//MISTRAL-7B DATASET v1.0 Category: RAM usage monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MMAP_SIZE 1024 * 1024 // 1MB
#define BUFFER_SIZE 64
#define FILENAME "/tmp/ram_usage.txt"

typedef struct {
    size_t used;
    size_t total;
} RamUsage;

RamUsage calculate_ram_usage(void* addr, size_t size) {
    size_t mapped_size = mmap(addr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mapped_size == -1) {
        perror("Error mapping memory");
        exit(EXIT_FAILURE);
    }

    RamUsage usage;
    usage.used = mapped_size;
    usage.total = size;

    munmap(addr, mapped_size);
    return usage;
}

void print_ram_usage(const char* label, const RamUsage* usage) {
    printf("%s: used %ld bytes (%lf%%), total %ld bytes\n", label, usage->used, (double)usage->used / (double)usage->total * 100, usage->total);
}

int main() {
    void* mmap_addr;
    RamUsage initial_ram_usage = calculate_ram_usage(&mmap_addr, MMAP_SIZE);

    int fd = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    while (1) {
        RamUsage current_ram_usage = calculate_ram_usage(mmap_addr, MMAP_SIZE);
        size_t printed_bytes = snprintf(buffer, BUFFER_SIZE, "%s: used %ld bytes (%lf%%), total %ld bytes\n", "Current", current_ram_usage.used, (double)current_ram_usage.used / (double)current_ram_usage.total * 100, current_ram_usage.total);
        write(fd, buffer, printed_bytes);

        if (current_ram_usage.used > initial_ram_usage.used) {
            print_ram_usage("Initial", &initial_ram_usage);
            print_ram_usage("Current", &current_ram_usage);
            printf("RAM usage has increased! Exiting...\n");
            break;
        }

        usleep(100000); // Sleep for 100ms
    }

    close(fd);
    munmap(mmap_addr, MMAP_SIZE);
    return 0;
}