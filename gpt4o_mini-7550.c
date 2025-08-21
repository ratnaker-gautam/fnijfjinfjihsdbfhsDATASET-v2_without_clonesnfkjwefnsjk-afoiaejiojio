//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TEMP_THRESHOLD_HIGH 30.0
#define TEMP_THRESHOLD_LOW 15.0

void displayTemperature(float temp) {
    printf("Current Temperature: %.2f °C\n", temp);

    if (temp > TEMP_THRESHOLD_HIGH) {
        printf("Warning: It's getting hot! Stay hydrated and cool down.\n");
    } else if (temp < TEMP_THRESHOLD_LOW) {
        printf("Caution: It's pretty chilly! Make sure to dress warmly.\n");
    } else {
        printf("Temperature is just right! Enjoy your day!\n");
    }
}

float generateRandomTemperature(float min, float max) {
    return min + (float)(rand()) / (float)(RAND_MAX/(max - min));
}

void logTemperature(float temp) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    time_t now = time(NULL);
    fprintf(file, "Time: %s - Temperature: %.2f °C\n", ctime(&now), temp);
    fclose(file);
}

void startMonitoring() {
    printf("Starting the Temperature Monitoring System...\n");
    printf("Press Ctrl+C to stop monitoring.\n\n");

    while (1) {
        float currentTemperature = generateRandomTemperature(10.0, 35.0);
        displayTemperature(currentTemperature);
        logTemperature(currentTemperature);
        printf("===================================\n");
        
        // Wait for a second before the next reading
        sleep(1);
    }
}

int main() {
    // Seed for random temperature generation
    srand(time(NULL));

    startMonitoring();
    
    return 0;
}