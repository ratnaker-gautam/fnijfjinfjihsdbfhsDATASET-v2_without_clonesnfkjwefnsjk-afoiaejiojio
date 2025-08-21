//MISTRAL-7B DATASET v1.0 Category: RAM usage monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/types.h>
#include <errno.h>
#include <stdint.h>

#define HEAP_SIZE 1024 * 1024
#define BUFFER_SIZE 1024
#define FILENAME "/tmp/ram_monitor.log"

typedef struct HeapStats {
    size_t allocated;
    size_t freed;
} HeapStats;

void* my_malloc(size_t size) {
    void* ptr = mmap(NULL, size + sizeof(HeapStats), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if (ptr == MAP_FAILED) {
        perror("mmap failed");
        exit(EXIT_FAILURE);
    }

    HeapStats* heap_stats = (HeapStats*)((char*)ptr - sizeof(HeapStats));
    heap_stats->allocated += size;

    return (void*)((char*)ptr + sizeof(HeapStats));
}

void my_free(void* ptr) {
    if (!ptr) {
        return;
    }

    size_t size = getpagesize() * ((size_t)ptr / getpagesize());
    HeapStats* heap_stats = (HeapStats*)((char*)ptr - sizeof(HeapStats));

    heap_stats->freed += size;
    munmap(ptr, size + sizeof(HeapStats));
}

void print_heap_stats() {
    HeapStats heap_stats;
    char filename[BUFFER_SIZE];
    int fd;

    heap_stats.allocated = 0;
    heap_stats.freed = 0;

    fd = open(FILENAME, O_RDONLY);
    if (fd > 0) {
        ssize_t bytes_read;
        char buffer[BUFFER_SIZE];

        while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
            sscanf(buffer, "%zu %zu", &heap_stats.allocated, &heap_stats.freed);
            break;
        }

        close(fd);
    }

    printf("\nHeap Stats:\n");
    printf("-----------\n");
    printf("Allocated: %zu bytes\n", heap_stats.allocated);
    printf("Freed: %zu bytes\n", heap_stats.freed);

    fd = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd > 0) {
        dprintf(fd, "%zu %zu", heap_stats.allocated, heap_stats.freed);
        close(fd);
    }
}

int main() {
    int i;
    char* str;

    setbuf(stdout, NULL);

    printf("RAM Usage Monitor v1.0.0\n");
    printf("---------------------------\n");

    while (1) {
        print_heap_stats();
        sleep(5);
    }

    for (i = 0; i < 100000; i++) {
        str = (char*)my_malloc(sizeof(char) * 1024);
        memset(str, 'a', 1024);
        my_free(str);
    }

    print_heap_stats();
    exit(EXIT_SUCCESS);
}