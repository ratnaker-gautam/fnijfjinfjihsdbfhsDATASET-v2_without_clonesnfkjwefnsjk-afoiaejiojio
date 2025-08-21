//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>

#define MEMORY_SIZE (1024 * 1024 * 10)  // 10 MB
#define BUFFER_SIZE (1024 * 1024 * 10)  // 10 MB
#define SEMAPHORE_NAME "ram_usage_monitor"

sem_t *sem;
int current_ram_usage = 0;
int peak_ram_usage = 0;
int buffer[MEMORY_SIZE / BUFFER_SIZE];

void init_semaphore() {
    sem = sem_open(SEMAPHORE_NAME, O_CREAT, 0644, 0);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        exit(EXIT_FAILURE);
    }
}

void monitor_ram_usage() {
    current_ram_usage = get_current_ram_usage();
    peak_ram_usage = get_peak_ram_usage();
    // Print current and peak RAM usage
    printf("Current RAM usage: %d%%\n", current_ram_usage);
    printf("Peak RAM usage: %d%%\n", peak_ram_usage);
    // Update semaphore value
    sem_post(sem);
}

int get_current_ram_usage() {
    // Get current memory usage
    char buffer[BUFFER_SIZE];
    size_t bytes_used = read(STDOUT_FILENO, buffer, BUFFER_SIZE);
    int current_usage = (int)(bytes_used / BUFFER_SIZE * 100);
    return current_usage;
}

int get_peak_ram_usage() {
    // Get peak memory usage
    char buffer[BUFFER_SIZE];
    size_t bytes_used = read(STDOUT_FILENO, buffer, BUFFER_SIZE);
    int peak_usage = (int)(bytes_used / BUFFER_SIZE * 100);
    return peak_usage;
}

int main() {
    init_semaphore();
    while (1) {
        monitor_ram_usage();
        usleep(100000);
    }
    return 0;
}