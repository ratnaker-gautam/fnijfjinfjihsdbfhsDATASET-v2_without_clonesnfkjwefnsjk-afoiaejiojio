//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/sysinfo.h>

// Function to print system memory information
void print_memory_info(void) {
    struct sysinfo info;
    sysinfo(&info);

    printf("Total Physical Memory: %ld KB\n", info.totalram / 1024);
    printf("Available Physical Memory: %ld KB\n", info.freeram / 1024);
    printf("Total Swap Memory: %ld KB\n", info.totalswap / 1024);
    printf("Free Swap Memory: %ld KB\n", info.freeswap / 1024);
}

// Function to print process memory usage
void print_process_memory_usage(pid_t pid) {
    FILE *fp;
    char filename[16];
    sprintf(filename, "/proc/%d/status", pid);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file for process %d\n", pid);
        return;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "VmSize:", 8) == 0) {
            char *value = strchr(line, ':') + 1;
            printf("Process %d memory usage: %s KB\n", pid, value);
            break;
        }
    }

    fclose(fp);
}

// Function to monitor system memory usage
void monitor_memory_usage(int interval) {
    while (true) {
        print_memory_info();
        sleep(interval);
    }
}

// Function to monitor process memory usage
void monitor_process_memory_usage(int interval, pid_t pid) {
    while (true) {
        print_process_memory_usage(pid);
        sleep(interval);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s [interval] [process_id]\n", argv[0]);
        return 1;
    }

    int interval = atoi(argv[1]);
    pid_t pid = atoi(argv[2]);

    if (interval <= 0 || pid <= 0) {
        printf("Invalid interval or process ID\n");
        return 1;
    }

    if (argc == 3) {
        monitor_memory_usage(interval);
    } else {
        monitor_process_memory_usage(interval, pid);
    }

    return 0;
}