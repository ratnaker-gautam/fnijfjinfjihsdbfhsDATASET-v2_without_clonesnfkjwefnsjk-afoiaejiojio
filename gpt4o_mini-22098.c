//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define TEMP_THRESHOLD 75.0   // Threshold for warning
#define SLEEP_DURATION 2      // Duration to check temperature again (in seconds)

// Function to simulate getting the current temperature from a sensor
float get_current_temperature() {
    // Generate a random temperature between 60°F and 100°F
    return 60.0 + (rand() % 401) / 10.0;
}

// Function to log temperature readings to a file
void log_temperature(float temperature) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        fprintf(stderr, "Error opening log file!\n");
        exit(1);
    }
    
    time_t now;
    time(&now);
    fprintf(file, "Temperature: %.1f°F at %s", temperature, ctime(&now));
    
    fclose(file);
}

// Function to check if the temperature exceeds the threshold
void check_temperature(float temperature) {
    if (temperature > TEMP_THRESHOLD) {
        printf("⚠️  Warning! High temperature detected: %.1f°F\n", temperature);
    } else {
        printf("✅ Temperature is normal: %.1f°F\n", temperature);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    printf("🚀 Starting Temperature Monitor...\n");
    printf("📈 Monitoring temperature every %d seconds...\n", SLEEP_DURATION);
    
    while (1) {
        float current_temperature = get_current_temperature();
        
        // Log the current temperature
        log_temperature(current_temperature);
        
        // Check the current temperature against the threshold
        check_temperature(current_temperature);

        // Sleep for the defined duration
        printf("⏳ Waiting for %d seconds...\n", SLEEP_DURATION);
        sleep(SLEEP_DURATION);
    }

    return 0;
}