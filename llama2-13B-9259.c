//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <math.h>

#define BUFFER_SIZE 1024
#define GRANULARITY 10
#define WINDOW_SIZE 1000

typedef struct {
    unsigned long int usage;
    unsigned long int max_usage;
    unsigned long int start_time;
} ram_usage_t;

ram_usage_t buffer[WINDOW_SIZE];
int buffer_head = 0;
int buffer_tail = 0;

void init_buffer() {
    for (int i = 0; i < WINDOW_SIZE; i++) {
        buffer[i].usage = 0;
        buffer[i].max_usage = 0;
        buffer[i].start_time = 0;
    }
}

void read_buffer() {
    for (int i = buffer_head; i < buffer_tail; i++) {
        ram_usage_t *cur = &buffer[i];
        cur->usage = get_ram_usage();
        cur->max_usage = get_max_ram_usage();
        cur->start_time = get_time();
        if (i == 0) {
            buffer_head = i;
        } else {
            buffer_tail = i;
        }
    }
}

void display_data() {
    for (int i = buffer_head; i < buffer_tail; i++) {
        ram_usage_t *cur = &buffer[i];
        printf("Usage at %ld: %ld MB\n", cur->start_time, cur->usage / 1024 / 1024);
    }
}

int get_ram_usage() {
    int page_count = get_page_count();
    return page_count * get_page_size();
}

int get_max_ram_usage() {
    int page_count = get_page_count();
    return page_count * get_page_size() * 2;
}

int get_page_count() {
    return sysconf(_SC_PHYS_PAGES);
}

int get_page_size() {
    return sysconf(_SC_PAGE_SIZE);
}

int get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec;
}

int main() {
    init_buffer();

    while (1) {
        read_buffer();
        display_data();
        sleep(1);
    }

    return 0;
}