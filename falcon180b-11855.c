//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000000
#define TRUE 1
#define FALSE 0

// Function to get the total used memory in bytes
unsigned long get_used_memory() {
    FILE *file = fopen("/proc/self/statm", "r");
    if (file == NULL) {
        return 0;
    }
    unsigned long used_memory = 0;
    fscanf(file, "%*s %*s %*s %*s %*s %ld", &used_memory);
    fclose(file);
    return used_memory;
}

// Function to print the current date and time
void print_date_time() {
    time_t now = time(NULL);
    char date_time[30];
    strftime(date_time, sizeof(date_time), "%Y-%m-%d %H:%M:%S", localtime(&now));
    printf("%s\n", date_time);
}

// Function to print the current RAM usage in bytes
void print_ram_usage(unsigned long used_memory) {
    printf("Current RAM usage: %ld bytes\n", used_memory);
}

// Function to print the current RAM usage in a formatted way
void print_formatted_ram_usage(unsigned long used_memory) {
    printf("Current RAM usage: ");
    if (used_memory < 1024) {
        printf("%ld bytes\n", used_memory);
    } else if (used_memory < 1024*1024) {
        printf("%.2f KB\n", (float)used_memory / 1024);
    } else {
        printf("%.2f MB\n", (float)used_memory / (1024*1024));
    }
}

// Function to print the current RAM usage every second
void monitor_ram_usage() {
    while (TRUE) {
        unsigned long used_memory = get_used_memory();
        if (used_memory == 0) {
            printf("Error: Failed to get RAM usage.\n");
            break;
        }
        print_date_time();
        print_formatted_ram_usage(used_memory);
        sleep(1);
    }
}

int main() {
    if (getuid()!= 0) {
        printf("Error: This program must be run as root.\n");
        return 1;
    }
    monitor_ram_usage();
    return 0;
}