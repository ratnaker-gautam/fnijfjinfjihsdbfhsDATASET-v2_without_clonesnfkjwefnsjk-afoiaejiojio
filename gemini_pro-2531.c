//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <sys/resource.h>

typedef struct mem_usage {
    size_t total_mem;
    size_t resident_mem;
    size_t shared_mem;
    size_t text_mem;
    size_t data_mem;
    size_t library_mem;
    size_t stack_mem;
} mem_usage;

int get_mem_usage(mem_usage *mu) {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == -1) {
        return -1;
    }
    mu->total_mem = usage.ru_maxrss * 1024;
    mu->resident_mem = usage.ru_minflt * 1024;
    mu->shared_mem = usage.ru_majflt * 1024;
    mu->text_mem = usage.ru_ixrss * 1024;
    mu->data_mem = usage.ru_idrss * 1024;
    mu->library_mem = usage.ru_isrss * 1024;
    mu->stack_mem = usage.ru_inblock * 1024;
    return 0;
}

int print_mem_usage() {
    mem_usage mu;
    if (get_mem_usage(&mu) == -1) {
        return -1;
    }
    printf("Total memory: %lu bytes\n", mu.total_mem);
    printf("Resident memory: %lu bytes\n", mu.resident_mem);
    printf("Shared memory: %lu bytes\n", mu.shared_mem);
    printf("Text memory: %lu bytes\n", mu.text_mem);
    printf("Data memory: %lu bytes\n", mu.data_mem);
    printf("Library memory: %lu bytes\n", mu.library_mem);
    printf("Stack memory: %lu bytes\n", mu.stack_mem);
    return 0;
}

int main() {
    pid_t pid = -1;
    switch (pid = fork()) {
        case -1:
            perror("fork");
            exit(EXIT_FAILURE);
        case 0:
            while (1) {
                malloc(1024 * 1024);
                print_mem_usage();
                sleep(1);
            }
            exit(EXIT_SUCCESS);
        default:
            while (1) {
                print_mem_usage();
                sleep(1);
            }
            exit(EXIT_SUCCESS);
    }
    return EXIT_SUCCESS;
}