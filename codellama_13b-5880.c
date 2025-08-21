//Code Llama-13B DATASET v1.0 Category: RAM usage monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define RAM_SIZE 1024
#define SLEEP_TIME 1000

int main() {
    struct timeval tv;
    int i, j, k;
    char buffer[1024];

    printf("RAM Usage Monitor\n");

    while (1) {
        gettimeofday(&tv, NULL);
        printf("[%ld.%06ld] ", tv.tv_sec, tv.tv_usec);

        // Read RAM usage
        int ram_usage = getRAMUsage();
        printf("RAM Usage: %d%%\n", ram_usage);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}

int getRAMUsage() {
    // Read RAM usage
    FILE *fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        printf("Error opening /proc/meminfo\n");
        return -1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "MemTotal") != NULL) {
            int mem_total = atoi(strtok(line, ":"));
            int mem_free = atoi(strtok(NULL, ":"));
            int ram_usage = (mem_total - mem_free) / mem_total * 100;
            return ram_usage;
        }
    }

    fclose(fp);
    return -1;
}