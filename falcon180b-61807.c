//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SAMPLES 100
#define SAMPLE_INTERVAL 5 // in seconds

struct sample {
    time_t timestamp;
    size_t ram_usage;
};

void log_ram_usage(FILE *log_file, size_t ram_usage) {
    time_t current_time = time(NULL);
    fprintf(log_file, "%.24s %zu\n", ctime(&current_time), ram_usage);
}

int main() {
    FILE *log_file = fopen("ram_usage.log", "w");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    struct sample samples[MAX_SAMPLES];
    int sample_count = 0;

    while (1) {
        // Get current RAM usage
        size_t ram_usage = 0;
        FILE *meminfo_file = fopen("/proc/meminfo", "r");
        if (meminfo_file == NULL) {
            printf("Error reading /proc/meminfo.\n");
            continue;
        }

        char line[1024];
        while (fgets(line, sizeof(line), meminfo_file)!= NULL) {
            if (strstr(line, "MemTotal")!= NULL) {
                char *token = strtok(line, ":");
                while (token!= NULL) {
                    if (strncmp(token, "kB", 3) == 0) {
                        ram_usage = atoi(token) * 1024;
                        break;
                    }
                    token = strtok(NULL, ":");
                }
                break;
            }
        }

        fclose(meminfo_file);

        // Log RAM usage
        log_ram_usage(log_file, ram_usage);

        // Remove oldest sample if necessary
        if (sample_count >= MAX_SAMPLES) {
            samples[0].ram_usage = 0;
            sample_count--;
        }

        // Add new sample
        samples[sample_count].timestamp = time(NULL);
        samples[sample_count].ram_usage = ram_usage;
        sample_count++;

        // Wait for next sample interval
        sleep(SAMPLE_INTERVAL);
    }

    fclose(log_file);
    return 0;
}