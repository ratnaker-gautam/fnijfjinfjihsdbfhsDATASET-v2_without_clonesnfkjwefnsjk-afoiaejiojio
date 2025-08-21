//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LINE_LEN 1024

int main() {
    // Get the initial CPU usage.
    FILE *cpuinfo = fopen("/proc/stat", "r");
    if (cpuinfo == NULL) {
        perror("Failed to open /proc/stat");
        return 1;
    }
    char line[MAX_LINE_LEN];
    if (fgets(line, MAX_LINE_LEN, cpuinfo) == NULL) {
        perror("Failed to read from /proc/stat");
        fclose(cpuinfo);
        return 1;
    }
    fclose(cpuinfo);

    // Parse the CPU usage line.
    char *tokens[10];
    int num_tokens = 0;
    char *token = strtok(line, " ");
    while (token != NULL && num_tokens < 10) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
    if (num_tokens < 10) {
        fprintf(stderr, "Failed to parse /proc/stat\n");
        return 1;
    }

    // Calculate the initial CPU usage percentage.
    long long total_time = 0;
    for (int i = 0; i < 10; i++) {
        total_time += strtoll(tokens[i], NULL, 10);
    }
    long long idle_time = strtoll(tokens[4], NULL, 10);
    double cpu_usage_initial = 100.0 * (total_time - idle_time) / total_time;

    // Sleep for a second.
    sleep(1);

    // Get the final CPU usage.
    cpuinfo = fopen("/proc/stat", "r");
    if (cpuinfo == NULL) {
        perror("Failed to open /proc/stat");
        return 1;
    }
    if (fgets(line, MAX_LINE_LEN, cpuinfo) == NULL) {
        perror("Failed to read from /proc/stat");
        fclose(cpuinfo);
        return 1;
    }
    fclose(cpuinfo);

    // Parse the CPU usage line.
    num_tokens = 0;
    token = strtok(line, " ");
    while (token != NULL && num_tokens < 10) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
    if (num_tokens < 10) {
        fprintf(stderr, "Failed to parse /proc/stat\n");
        return 1;
    }

    // Calculate the final CPU usage percentage.
    total_time = 0;
    for (int i = 0; i < 10; i++) {
        total_time += strtoll(tokens[i], NULL, 10);
    }
    idle_time = strtoll(tokens[4], NULL, 10);
    double cpu_usage_final = 100.0 * (total_time - idle_time) / total_time;

    // Print the CPU usage.
    printf("CPU usage: %.2f%%\n", cpu_usage_final - cpu_usage_initial);

    return 0;
}