//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <signal.h>
#include <time.h>

#define MAX_PROCESSES 1024
#define BUF_SIZE 256

void sigint_handler(int signum) {
    printf("\nExiting RAM usage monitor...\n");
    exit(0);
}

void display_memory_usage() {
    struct sysinfo info;
    if (sysinfo(&info) != 0) {
        perror("sysinfo");
        exit(EXIT_FAILURE);
    }

    long total_ram = info.totalram / (1024 * 1024);
    long free_ram = info.freeram / (1024 * 1024);
    long used_ram = total_ram - free_ram;

    printf("Total RAM: %ld MB\n", total_ram);
    printf("Used RAM: %ld MB\n", used_ram);
    printf("Free RAM: %ld MB\n", free_ram);
}

void display_processes_memory_usage() {
    char buffer[BUF_SIZE];
    FILE* file = fopen("/proc/meminfo", "r");
    if (!file) {
        perror("Could not open /proc/meminfo");
        exit(EXIT_FAILURE);
    }

    printf("\nProcesses memory usage:\n");
    while (fgets(buffer, BUF_SIZE, file) != NULL) {
        printf("%s", buffer);
    }

    fclose(file);
}

void display_top_processes() {
    printf("\nTop memory consuming processes:\n");
    char command[BUF_SIZE];
    snprintf(command, sizeof(command), "ps -eo pid,comm,%mem --sort=-%mem | head -n 11");
    system(command);
}

int main() {
    signal(SIGINT, sigint_handler);

    while (1) {
        printf("\n=== RAM Usage Monitor ===\n");
        display_memory_usage();
        display_processes_memory_usage();
        display_top_processes();

        printf("\nRefresh rate: 5 seconds\n");
        sleep(5);
    }

    return 0;
}