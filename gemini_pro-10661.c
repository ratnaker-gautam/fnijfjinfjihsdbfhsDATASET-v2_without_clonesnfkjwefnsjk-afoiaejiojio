//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    // Get the number of processors on the system
    long num_processors = sysconf(_SC_NPROCESSORS_ONLN);

    // Create an array of file pointers, one for each processor
    FILE *f[num_processors];

    // Open the files
    for (long i = 0; i < num_processors; i++) {
        char filename[64];
        sprintf(filename, "/proc/stat");
        f[i] = fopen(filename, "r");
        if (f[i] == NULL) {
            perror("fopen");
            return EXIT_FAILURE;
        }
    }

    // Get the current time
    struct timeval start_time;
    gettimeofday(&start_time, NULL);

    // Read the files
    char line[1024];
    long long total_idle_time = 0;
    long long total_nonidle_time = 0;
    for (long i = 0; i < num_processors; i++) {
        long long idle_time;
        long long nonidle_time;
        while (fgets(line, sizeof(line), f[i]) != NULL) {
            if (strncmp(line, "cpu", 3) == 0) {
                sscanf(line, "cpu  %lld %lld", &idle_time, &nonidle_time);
                total_idle_time += idle_time;
                total_nonidle_time += nonidle_time;
            }
        }
    }

    // Get the current time
    struct timeval end_time;
    gettimeofday(&end_time, NULL);

    // Calculate the CPU usage
    double cpu_usage = (double) (total_nonidle_time - total_idle_time) / (double) (end_time.tv_sec - start_time.tv_sec);

    // Print the CPU usage
    printf("CPU Usage: %.2f%%\n", cpu_usage * 100.0);

    // Close the files
    for (long i = 0; i < num_processors; i++) {
        fclose(f[i]);
    }

    return EXIT_SUCCESS;
}