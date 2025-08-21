//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void display_header() {
    printf("==================================================\n");
    printf("              SYSTEM MONITORING TOOL             \n");
    printf("==================================================\n");
}

void display_cpu_info() {
    printf("----- CPU Information -----\n");
    FILE *cpu_file;
    char buffer[1024];

    cpu_file = fopen("/proc/cpuinfo", "r");
    if (cpu_file == NULL) {
        perror("Failed to open /proc/cpuinfo");
        return;
    }

    while (fgets(buffer, sizeof(buffer), cpu_file)) {
        if (strstr(buffer, "model name")) {
            printf("%s", buffer);
            break;
        }
    }
    fclose(cpu_file);
}

void display_memory_info() {
    printf("----- Memory Information -----\n");
    FILE *mem_file;
    char buffer[1024];

    mem_file = fopen("/proc/meminfo", "r");
    if (mem_file == NULL) {
        perror("Failed to open /proc/meminfo");
        return;
    }

    while (fgets(buffer, sizeof(buffer), mem_file)) {
        if (strstr(buffer, "MemTotal") || strstr(buffer, "MemFree")) {
            printf("%s", buffer);
        }
    }
    fclose(mem_file);
}

void display_load_average() {
    printf("----- Load Average -----\n");
    double load[3];
    getloadavg(load, 3);
    printf("1 Minute: %.2f, 5 Minutes: %.2f, 15 Minutes: %.2f\n", load[0], load[1], load[2]);
}

void display_disk_usage() {
    printf("----- Disk Usage -----\n");
    FILE *disk_file;
    char command[] = "df -h";
    system(command);
}

void display_current_time() {
    printf("----- Current Date and Time -----\n");
    system("date");
}

void display_system_info() {
    display_header();
    display_cpu_info();
    display_memory_info();
    display_load_average();
    display_disk_usage();
    display_current_time();
}

int main() {
    while (1) {
        display_system_info();
        printf("==================================================\n");
        printf("Refreshing in 5 seconds...\n");
        sleep(5);
    }
    return 0;
}