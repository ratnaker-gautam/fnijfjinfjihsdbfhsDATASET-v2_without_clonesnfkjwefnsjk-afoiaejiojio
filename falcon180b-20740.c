//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFF_SIZE 1024

// Function to get CPU usage
double get_cpu_usage(void) {
    FILE *file;
    char buff[BUFF_SIZE];
    double cpu_usage = 0.0;
    int total_cpu_time = 0, idle_cpu_time = 0;

    file = fopen("/proc/stat", "r");
    if (file == NULL) {
        printf("Error: Cannot open /proc/stat\n");
        exit(1);
    }

    while (fgets(buff, BUFF_SIZE, file)!= NULL) {
        sscanf(buff, "cpu %d %d %d %d", &total_cpu_time, &idle_cpu_time, NULL, NULL);
    }

    cpu_usage = (double) (total_cpu_time - idle_cpu_time) / total_cpu_time * 100.0;

    fclose(file);
    return cpu_usage;
}

// Function to print CPU usage
void print_cpu_usage(double cpu_usage) {
    printf("CPU Usage: %.2f%%\n", cpu_usage);
}

int main() {
    double cpu_usage;
    int interval = 1; // In seconds

    while (1) {
        cpu_usage = get_cpu_usage();
        print_cpu_usage(cpu_usage);
        sleep(interval);
    }

    return 0;
}