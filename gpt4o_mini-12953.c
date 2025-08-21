//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_SAMPLES 100

// Function to generate a simulated temperature reading
float generateTemperature() {
    // Creating a wave-like temperature pattern
    float baseTemp = 20.0; // Base temperature in Celsius
    float fluctuation = (rand() % 501) / 100.0; // Fluctuation between 0 to 5 degrees
    return baseTemp + fluctuation * ((rand() % 2 == 0) ? 1 : -1);
}

// Function to display temperature readings in a creative way
void displayTemperature(float temperatures[], int count) {
    printf("\n=====================\n");
    printf("   Temperature Log   \n");
    printf("=====================\n");
    
    for (int i = 0; i < count; i++) {
        printf("Sample %2d: %5.2f °C\n", i + 1, temperatures[i]);
        if (temperatures[i] > 25.0) {
            printf("Warning: High Temperature! (Sample %2d)\n", i + 1);
        } else if (temperatures[i] < 15.0) {
            printf("Caution: Low Temperature! (Sample %2d)\n", i + 1);
        }
    }
    
    printf("=====================\n");
}

// Main function to orchestrate the temperature monitoring
int main() {
    srand(time(NULL)); // Initialize random seed
    float temperatures[MAX_SAMPLES];
    int count = 0;
    
    printf("Welcome to the Artistic Temperature Monitor!\n");
    
    while (1) {
        if (count >= MAX_SAMPLES) {
            printf("Sample limit reached. Exiting...\n");
            break;
        }
        
        // Generate a new temperature reading
        float temp = generateTemperature();
        temperatures[count] = temp;

        // Display current status
        printf("Current Temperature: %.2f °C\n", temp);
        
        // Simulate work done in real-time sensor monitoring
        sleep(1); // Sleep for 1 second
        
        count++;
    }
    
    // Final display
    displayTemperature(temperatures, count);
    
    return 0;
}