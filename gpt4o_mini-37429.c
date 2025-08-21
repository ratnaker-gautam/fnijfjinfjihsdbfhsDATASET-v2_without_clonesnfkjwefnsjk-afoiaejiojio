//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 256
#define INTERVAL 5 // Measurement interval in seconds
#define MAX_SAMPLES 10 // Maximum samples to store

typedef struct {
    int signal_strength; // In dBm
    double timestamp; // Timestamp of the sample
} Sample;

void get_signal_strength(Sample *sample) {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    // Command to get the signal strength
    fp = popen("iwconfig 2>/dev/null | grep 'Signal level='", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return;
    }

    if (fgets(buffer, sizeof(buffer)-1, fp) != NULL) {
        // Parse the signal strength from the command output
        char *level_start = strstr(buffer, "Signal level=");
        if (level_start) {
            sscanf(level_start, "Signal level=%d", &sample->signal_strength);
            sample->timestamp = (double)time(NULL);
        }
    }

    pclose(fp);
}

void print_samples(Sample samples[], int count) {
    printf("\n--- Wi-Fi Signal Strength Samples ---\n");
    printf("%-15s%-10s\n", "Timestamp", "Strength (dBm)");

    for (int i = 0; i < count; i++) {
        printf("%-15.0f%-10d\n", samples[i].timestamp, samples[i].signal_strength);
    }
    
    printf("------------------------------------\n");
}

int main() {
    Sample samples[MAX_SAMPLES];
    int sample_count = 0;

    printf("Starting Wi-Fi Signal Strength Analyzer...\n");
    printf("Collecting signal strengths every %d seconds. Press Ctrl+C to exit.\n\n", INTERVAL);

    while (sample_count < MAX_SAMPLES) {
        get_signal_strength(&samples[sample_count]);
        sample_count++;
        sleep(INTERVAL);
    }

    print_samples(samples, sample_count);

    return 0;
}