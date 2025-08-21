//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Function to read current temperature (simulated)
float read_current_temperature() {
    // Simulating temperature readings for demonstration
    return (float)(rand() % 3000) / 100.0; // Returns a float between 0.0 and 30.0
}

// Function to display temperature
void display_temperature(float temperature) {
    printf("Current Temperature: %.2f °C\n", temperature);
}

// Function to check the temperature and alert if necessary
void check_temperature(float temperature) {
    if (temperature < 15.0) {
        printf("Alert: Temperature is too low! Stay warm!\n");
    } else if (temperature > 25.0) {
        printf("Alert: Temperature is too high! Stay cool!\n");
    } else {
        printf("Temperature is within the safe limits.\n");
    }
}

// Main monitoring function
void monitor_temperature() {
    float current_temp;
    
    // Infinite loop to keep monitoring
    while (1) {
        // Reading temperature
        current_temp = read_current_temperature();
        // Display the current temperature
        display_temperature(current_temp);
        // Check if temperature is in the safe range
        check_temperature(current_temp);
        
        // Wait for 2 seconds before the next reading
        sleep(2);  
    }
}

int main() {
    // Seed for random number generation
    srand((unsigned int)time(NULL));
    
    printf("Starting Temperature Monitoring System...\n");
    printf("Press Ctrl+C to exit.\n");
    
    // Call the temperature monitoring function
    monitor_temperature();
    
    return 0;
}