//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_SAMPLES 10
#define TEMP_THRESHOLD_HIGH 75
#define TEMP_THRESHOLD_LOW 32

void generate_temperature(float *tempArr, int size);
void analyze_temperature(float *tempArr, int size);
void display_temperature(float *tempArr, int size);
void alert_high_temperature(float temp);
void alert_low_temperature(float temp);

int main() {
    // Seed random number generator
    srand(time(NULL));

    float temperatures[NUM_SAMPLES];
    
    while (1) {
        // Generate random temperatures
        generate_temperature(temperatures, NUM_SAMPLES);
        
        // Analyze the generated temperatures
        analyze_temperature(temperatures, NUM_SAMPLES);
        
        // Display the generated temperatures
        display_temperature(temperatures, NUM_SAMPLES);
        
        // Sleep for a while before next iteration
        sleep(5); // simulate time delay for temperature sampling
    }

    return 0;
}

void generate_temperature(float *tempArr, int size) {
    for (int i = 0; i < size; ++i) {
        // Random temperature values between 20 and 100
        tempArr[i] = ((float)rand() / RAND_MAX) * (100 - 20) + 20;
    }
}

void analyze_temperature(float *tempArr, int size) {
    for (int i = 0; i < size; ++i) {
        if (tempArr[i] > TEMP_THRESHOLD_HIGH) {
            alert_high_temperature(tempArr[i]);
        } else if (tempArr[i] < TEMP_THRESHOLD_LOW) {
            alert_low_temperature(tempArr[i]);
        }
    }
}

void display_temperature(float *tempArr, int size) {
    printf("Temperature Readings:\n");
    for (int i = 0; i < size; ++i) {
        printf("Sample %d: %.2f°F\n", i + 1, tempArr[i]);
    }
    printf("------------------------------------\n");
}

void alert_high_temperature(float temp) {
    printf("Alert: High temperature detected: %.2f°F!\n", temp);
}

void alert_low_temperature(float temp) {
    printf("Alert: Low temperature detected: %.2f°F!\n", temp);
}