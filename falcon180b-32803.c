//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define TOTAL_SAMPLES 10
#define SAMPLE_INTERVAL 1 // in seconds

// Function to get CPU usage as a percentage
double get_cpu_usage() {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return (double)usage.ru_utime.tv_sec + (double)usage.ru_utime.tv_usec / 1000000;
}

// Function to print a horizontal progress bar
void print_progress_bar(double progress) {
    int num_hashes = (int)(progress * 50);
    for (int i = 0; i < 50; i++) {
        if (i < num_hashes) {
            printf("#");
        } else if (i == num_hashes) {
            printf("=");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

int main() {
    // Initialize variables
    double cpu_usage[TOTAL_SAMPLES] = {0};
    time_t start_time = time(NULL);

    // Loop to take samples and calculate average CPU usage
    for (int i = 0; i < TOTAL_SAMPLES; i++) {
        sleep(SAMPLE_INTERVAL);
        double current_cpu_usage = get_cpu_usage();
        cpu_usage[i] = current_cpu_usage;
    }

    // Calculate and print average CPU usage
    double average_cpu_usage = 0;
    for (int i = 0; i < TOTAL_SAMPLES; i++) {
        average_cpu_usage += cpu_usage[i];
    }
    average_cpu_usage /= TOTAL_SAMPLES;

    printf("Average CPU usage over the last %d seconds: %.2f%%\n", SAMPLE_INTERVAL, average_cpu_usage);

    // Print a horizontal progress bar to visualize CPU usage
    print_progress_bar(average_cpu_usage / 100);

    return 0;
}