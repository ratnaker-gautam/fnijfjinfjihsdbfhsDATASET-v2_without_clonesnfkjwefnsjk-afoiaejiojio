//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 1024

// Function to read CPU usage from file
double read_cpu_usage(char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    char buf[1024];
    double cpu_usage = 0;
    while (read(fd, buf, 1024) > 0) {
        if (strstr(buf, "cpu usage:")!= NULL) {
            char *value = strtok(buf, ":");
            cpu_usage = atof(value);
            break;
        }
    }

    close(fd);
    return cpu_usage;
}

// Function to print CPU usage in a surrealist style
void surreal_print_cpu_usage(double cpu_usage) {
    if (cpu_usage < 1) {
        printf("The CPU is dozing off in a field of lavender.\n");
    } else if (cpu_usage < 10) {
        printf("A lone CPU dances in the moonlight.\n");
    } else if (cpu_usage < 50) {
        printf("The CPU is a hummingbird flitting from flower to flower.\n");
    } else if (cpu_usage < 75) {
        printf("The CPU is a racehorse galloping across the plains.\n");
    } else {
        printf("The CPU is a rocket blasting off into space.\n");
    }
}

int main() {
    // Open file containing CPU usage
    char filename[1024];
    snprintf(filename, 1024, "/proc/%d/stat", getpid());

    // Read CPU usage
    double cpu_usage = read_cpu_usage(filename);

    // Print CPU usage
    surreal_print_cpu_usage(cpu_usage);

    return 0;
}