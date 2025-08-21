//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Function to get the simulated temperature reading
float getTemperature() {
    // For demonstration, we will generate a random temperature
    // simulating a temperature sensor. The range is set from -10 to 40 degree Celsius
    return ((float)rand() / RAND_MAX) * 50 - 10;
}

// Function to display the current temperature to the user
void displayTemperature(float temperature) {
    // Format the temperature nicely
    printf("Current Temperature: %.2f °C\n", temperature);
    
    // Display a peaceful message based on the temperature
    if (temperature < 0) {
        printf("It's a chilly day. Stay warm and cozy!\n");
    } else if (temperature >= 0 && temperature <= 20) {
        printf("The air is fresh and invigorating. A lovely day to enjoy nature!\n");
    } else if (temperature > 20 && temperature <= 30) {
        printf("A warm day awaits you! Perfect for a leisurely stroll.\n");
    } else {
        printf("It's quite hot out. Stay hydrated and take it easy!\n");
    }
}

// Function to save the temperature reading to a log file
void saveTemperatureLog(float temperature) {
    FILE *logFile;
    logFile = fopen("temperature_log.txt", "a"); // Append to the log file
    
    if (logFile == NULL) {
        perror("Error opening file");
        return;
    }
    
    fprintf(logFile, "Temperature recorded: %.2f °C\n", temperature);
    fclose(logFile);
}

// Function to monitor temperature at set intervals
void monitorTemperature(int interval) {
    printf("Starting temperature monitoring...\n");
    
    while (1) {
        float temperature = getTemperature();
        displayTemperature(temperature);
        saveTemperatureLog(temperature);
        printf("Monitoring next in %d seconds...\n", interval);
        sleep(interval); // Wait for the specified interval
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    int interval = 5; // Set monitoring interval to 5 seconds
    printf("Temperature Monitor Application\n");
    printf("Monitoring temperature every %d seconds...\n", interval);
    
    // Start monitoring temperature
    monitorTemperature(interval);
    
    return 0;
}