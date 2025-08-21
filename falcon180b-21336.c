//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define MAX_SAMPLES 100
#define MAX_SSID_LEN 32

struct {
    int signal;
    int noise;
    char ssid[MAX_SSID_LEN];
} samples[MAX_SAMPLES];

int sample_count = 0;

void add_sample(int signal, int noise, const char* ssid) {
    if (sample_count >= MAX_SAMPLES) {
        printf("Error: Sample buffer is full.\n");
        return;
    }

    strncpy(samples[sample_count].ssid, ssid, MAX_SSID_LEN);
    samples[sample_count].signal = signal;
    samples[sample_count].noise = noise;

    sample_count++;
}

void print_samples() {
    if (sample_count == 0) {
        printf("No samples collected.\n");
        return;
    }

    printf("Signal Strength Samples:\n");
    printf("-------------------------\n");
    printf("SSID\tSignal\tNoise\n");

    for (int i = 0; i < sample_count; i++) {
        printf("%-32s\t%d\t%d\n", samples[i].ssid, samples[i].signal, samples[i].noise);
    }
}

void calculate_average_signal_strength() {
    if (sample_count == 0) {
        printf("No samples collected.\n");
        return;
    }

    int total_signal = 0;
    int total_noise = 0;

    for (int i = 0; i < sample_count; i++) {
        total_signal += samples[i].signal;
        total_noise += samples[i].noise;
    }

    double avg_signal_strength = (double)total_signal / sample_count;
    double avg_noise_level = (double)total_noise / sample_count;

    printf("Average Signal Strength: %.2f dBm\n", avg_signal_strength);
    printf("Average Noise Level: %.2f dBm\n", avg_noise_level);
}

int main() {
    add_sample(70, 20, "MyWiFi");
    add_sample(60, 30, "MyWiFi");
    add_sample(80, 10, "MyWiFi");
    add_sample(50, 40, "MyWiFi");

    print_samples();

    calculate_average_signal_strength();

    return 0;
}