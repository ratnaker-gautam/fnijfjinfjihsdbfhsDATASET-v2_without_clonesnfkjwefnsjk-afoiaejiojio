//MISTRAL-7B DATASET v1.0 Category: RAM usage monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>

#define HEAP_SIZE (1024 * 1024) // 1MB Heap
#define LOG_FILE "/tmp/ram_usage.log"
#define BUF_SIZE 128

typedef struct {
    char timestamp[20];
    size_t ram_used;
} RamUsageLogEntry;

void log_ram_usage(size_t ram_used) {
    RamUsageLogEntry entry;
    struct tm *ptm;
    time_t now;

    time(&now);
    ptm = localtime(&now);
    strftime(entry.timestamp, sizeof(entry.timestamp), "%Y-%m-%d %H:%M:%S", ptm);

    entry.ram_used = ram_used;

    int fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    if (write(fd, &entry, sizeof(entry)) != sizeof(entry)) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    close(fd);
}

int main(void) {
    void *heap_start = mmap(NULL, HEAP_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (heap_start == MAP_FAILED) {
        perror("mmap");
        exit(EXIT_FAILURE);
    }

    puts("Press Ctrl+C to exit.");

    size_t heap_size = HEAP_SIZE;
    size_t ram_used = 0;

    while (1) {
        RamUsageLogEntry log_entry;
        int fd = open(LOG_FILE, O_RDONLY);
        if (fd < 0) {
            perror("open");
            continue;
        }

        ssize_t nread = read(fd, &log_entry, sizeof(log_entry));
        if (nread < 0) {
            perror("read");
            continue;
        }

        close(fd);

        ram_used = log_entry.ram_used;
        printf("RAM usage: %.2f%%\n", (float)ram_used / (float)heap_size * 100.0);
        log_ram_usage(ram_used + sizeof(RamUsageLogEntry));

        // Fill the heap with random data
        char *data = (char *)heap_start;
        for (size_t i = 0; i < heap_size; i++) {
            data[i] = rand() % 256;
        }

        usleep(500000); // Sleep for 500ms
    }

    munmap(heap_start, heap_size);

    return EXIT_SUCCESS;
}