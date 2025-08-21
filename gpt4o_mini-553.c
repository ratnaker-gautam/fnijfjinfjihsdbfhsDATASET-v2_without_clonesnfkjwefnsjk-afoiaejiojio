//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MIN_TEMP -20
#define MAX_TEMP 50

void displayTemperature(float temperature) {
    if (temperature <= MIN_TEMP) {
        printf("\n❄️  Freezing Point! Stay Warm!\n");
    } else if (temperature <= 0) {
        printf("\n🌡️  Brrr! It's Chilly!\n");
    } else if (temperature <= 20) {
        printf("\n🌿  A Pleasant Day!\n");
    } else if (temperature <= 35) {
        printf("\n☀️  Warm and Cozy!\n");
    } else {
        printf("\n🔥  It's Hot! Stay Hydrated!\n");
    }
}

float readTemperature() {
    // Simulating temperature reading with randomness
    return (float)(rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP);
}

void logTemperature(float temperature) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        perror("Could not open log file!");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "Logged Temperature: %.2f°C at %s", 
            temperature, ctime(&(time_t){time(NULL)}));
    fclose(file);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    printf("\n🔍 Temperature Monitoring System Initialized 🔍\n");
    printf("Monitoring temperatures in the range of %d°C to %d°C\n", MIN_TEMP, MAX_TEMP);
    printf("Press Ctrl+C to stop monitoring.\n\n");

    while (1) {
        float currentTemp = readTemperature();
        displayTemperature(currentTemp);
        logTemperature(currentTemp);

        // Visual separation line
        printf("=========================================\n");
        
        // Sleep for 5 seconds before the next reading
        sleep(5);
    }

    return 0;
}