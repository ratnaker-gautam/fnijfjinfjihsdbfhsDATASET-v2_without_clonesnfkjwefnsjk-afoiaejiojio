//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

#define PAGE_SIZE (4096)
#define HEAP_SIZE (1024 * 1024) // 1MB

typedef struct {
    size_t size;
    char *filename;
    void *address;
} HeapInfo;

HeapInfo *heap_info = NULL;
int heap_info_count = 0;

void *mmap_heap(size_t size) {
    int fd = open("/dev/zero", O_RDWR);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    void *address = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (address == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    return address;
}

void add_heap_info(size_t size, char *filename, void *address) {
    heap_info = realloc(heap_info, sizeof(HeapInfo) * ++heap_info_count);
    HeapInfo *info = heap_info + heap_info_count - 1;
    info->size = size;
    info->filename = filename;
    info->address = address;
}

void print_heap_info() {
    for (int i = 0; i < heap_info_count; i++) {
        HeapInfo *info = heap_info + i;
        printf("%-20s %10zu bytes %p\n", info->filename, info->size, info->address);
    }
}

size_t get_total_heap_size() {
    size_t total_size = 0;
    for (int i = 0; i < heap_info_count; i++) {
        total_size += heap_info[i].size;
    }
    return total_size;
}

int main() {
    printf("RAM Usage Monitor\n");
    printf("==================\n");
    printf("Press any key to start monitoring...\n");
    getchar();

    while (1) {
        size_t total_size = get_total_heap_size();
        printf("\nTotal heap size: %zu bytes\n", total_size);
        print_heap_info();
        sleep(1);
    }

    return 0;
}