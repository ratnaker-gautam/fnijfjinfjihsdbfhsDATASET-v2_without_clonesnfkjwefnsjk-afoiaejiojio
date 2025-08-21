//MISTRAL-7B DATASET v1.0 Category: RAM usage monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>

#define BUFFER_SIZE 1024
#define MMAP_SIZE (1024 * 1024) // 1MB

typedef struct {
    unsigned char data[BUFFER_SIZE];
    size_t read;
    size_t write;
} circular_buffer_t;

void init_buffer(circular_buffer_t *buffer) {
    buffer->read = 0;
    buffer->write = 0;
}

size_t write_buffer(circular_buffer_t *buffer, const void *data, size_t size) {
    size_t available = BUFFER_SIZE - buffer->read - 1;

    if (available < size) {
        return 0;
    }

    memcpy(buffer->data + buffer->read, data, size);
    buffer->read = (buffer->read + size) % BUFFER_SIZE;
    return size;
}

void print_buffer(const circular_buffer_t *buffer) {
    const unsigned char *ptr = buffer->data;
    size_t len = BUFFER_SIZE - buffer->write;

    printf("Read: %lld, Write: %lld, Size: %lld, Data: ",
           (long long)buffer->read, (long long)buffer->write, len);

    for (size_t i = 0; i < len; ++i) {
        if (i != 0) {
            putchar(' ');
        }
        putchar(ptr[i]);
    }

    printf("\n");
}

int main() {
    circular_buffer_t log_buffer;
    init_buffer(&log_buffer);

    void *mapped_memory = mmap(NULL, MMAP_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);

    if (mapped_memory == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    while (1) {
        size_t written = write_buffer(&log_buffer, mapped_memory, MMAP_SIZE);
        if (written != MMAP_SIZE) {
            fprintf(stderr, "Failed to write to buffer\n");
            break;
        }

        print_buffer(&log_buffer);

        sleep(1);
    }

    munmap(mapped_memory, MMAP_SIZE);

    return 0;
}