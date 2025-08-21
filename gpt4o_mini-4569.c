//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define THRESHOLD 30.0
#define SAMPLE_RATE 1 // in seconds
#define MAX_READINGS 10

void checkTemperature(float temperature) {
    if (temperature > THRESHOLD) {
        printf("ALERT! The temperature level has hit %.2f°C, exceeding the safe limit of %.2f°C!\n", temperature, THRESHOLD);
    } else {
        printf("Temperature is normal at %.2f°C.\n", temperature);
    }
}

float generateRandomTemperature() {
    float temp = (float)(rand() % 50); // Generates a random temperature between 0°C to 49.99°C
    return temp + (float)(rand() % 100) / 100.0; // Add decimal part
}

void logTemperature(float readings[], int index) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        fprintf(stderr, "Error opening log file!\n");
        exit(1);
    }
    fprintf(file, "Reading %d: %.2f°C\n", index + 1, readings[index]);
    fclose(file);
}

int main() {
    float temperatureReadings[MAX_READINGS];
    int count = 0;

    printf("Welcome to the SHOCKING Temperature Monitor!\n");
    printf("==============================================\n");
    printf("Monitoring temperature every %d seconds...\n", SAMPLE_RATE);
    
    srand(time(0));
    
    while (count < MAX_READINGS) {
        printf("Fetching temperature...\n");
        sleep(SAMPLE_RATE); // wait for the sample rate

        float currentTemperature = generateRandomTemperature();
        temperatureReadings[count] = currentTemperature;
        
        printf("The current temperature reading is: %.2f°C\n", currentTemperature);
        checkTemperature(currentTemperature);
        logTemperature(temperatureReadings, count);
        
        count++;
    }

    printf("Maximum temperature readings collected. Stopping...\n");
    printf("Final temperature readings:\n");
    
    for (int i = 0; i < count; i++) {
        printf("Reading %d: %.2f°C\n", i + 1, temperatureReadings[i]);
    }

    printf("All readings have been logged to 'temperature_log.txt'\n");
    printf("Thanks for using the SHOCKING Temperature Monitor! Stay safe!\n");

    return 0;
}