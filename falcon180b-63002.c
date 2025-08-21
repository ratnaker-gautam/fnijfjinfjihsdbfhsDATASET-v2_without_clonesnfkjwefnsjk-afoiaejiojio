//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

int main() {
    FILE* cpu_file = fopen("/proc/stat", "r");
    if (cpu_file == NULL) {
        printf("Error opening /proc/stat\n");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    fgets(buffer, BUFFER_SIZE, cpu_file);
    fclose(cpu_file);

    int total_cpu_time = 0;
    int idle_cpu_time = 0;

    // Parse the first line of the buffer to get the total CPU time
    char* line = strtok(buffer, " ");
    while (line!= NULL) {
        if (strcmp(line, "cpu") == 0) {
            line = strtok(NULL, " ");
            while (line!= NULL) {
                if (strcmp(line, "idle") == 0) {
                    idle_cpu_time = atoi(strtok(NULL, " "));
                } else if (strcmp(line, "total") == 0) {
                    total_cpu_time = atoi(strtok(NULL, " "));
                }
                line = strtok(NULL, " ");
            }
            break;
        }
        line = strtok(NULL, " ");
    }

    // Calculate the CPU usage percentage
    float cpu_usage = ((total_cpu_time - idle_cpu_time) * 100.0) / total_cpu_time;

    // Print the CPU usage percentage
    printf("CPU usage: %.2f%%\n", cpu_usage);

    return 0;
}