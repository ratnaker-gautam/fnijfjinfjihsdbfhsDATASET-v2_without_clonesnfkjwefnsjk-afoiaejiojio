//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SAMPLES 100
#define SAMPLE_INTERVAL 10 // in seconds

// Function to get current temperature in Celsius
float get_temperature() {
    FILE *fp;
    char line[100];
    float temp = 0;

    fp = popen("vcgencmd measure_temp", "r");
    if (fp!= NULL) {
        while (fgets(line, sizeof(line), fp)!= NULL) {
            sscanf(line, "temp=%.2f'C", &temp);
        }
        pclose(fp);
    }

    return temp;
}

// Function to calculate average temperature over a given number of samples
float calculate_average(float temps[], int num_samples) {
    float sum = 0;
    int i;

    for (i = 0; i < num_samples; i++) {
        sum += temps[i];
    }

    return sum / num_samples;
}

int main() {
    float temps[MAX_SAMPLES];
    float avg_temp;
    int num_samples = 0;
    time_t start_time, end_time;
    double elapsed_time;

    srand(time(NULL)); // seed the random number generator with current time

    // Get starting time
    start_time = time(NULL);

    // Take temperature readings every SAMPLE_INTERVAL seconds
    while (num_samples < MAX_SAMPLES) {
        temps[num_samples] = get_temperature();
        num_samples++;
        sleep(SAMPLE_INTERVAL);
    }

    // Calculate average temperature
    avg_temp = calculate_average(temps, num_samples);

    // Get ending time
    end_time = time(NULL);

    // Calculate elapsed time
    elapsed_time = difftime(end_time, start_time);

    // Print results
    printf("Average temperature: %.2f'C\n", avg_temp);
    printf("Elapsed time: %.2f seconds\n", elapsed_time);

    return 0;
}