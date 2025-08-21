//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Structure to hold smart device data
typedef struct {
    char name[50];
    float temperature;
    float humidity;
    int motionDetected;
} SmartDevice;

// Functions to simulate readings from the smart device
float generateRandomTemperature() {
    return (rand() % 30) + 15; // Random temperature between 15°C and 45°C
}

float generateRandomHumidity() {
    return (rand() % 101); // Random humidity between 0% and 100%
}

int generateRandomMotion() {
    return rand() % 2; // Randomly returns 0 (no motion) or 1 (motion detected)
}

// Function to check device readings and alert the user
void checkDeviceReadings(SmartDevice *device) {
    printf("Checking the status of %s...\n", device->name);
    // Alert conditions
    if (device->temperature > 30.0) {
        printf("Alert: Unusually high temperature detected! Current: %.2f°C\n", device->temperature);
    }
    if (device->humidity < 20.0) {
        printf("Alert: Unusually low humidity detected! Current: %.2f%%\n", device->humidity);
    }
    if (device->motionDetected) {
        printf("Alert: Motion detected in the %s!\n", device->name);
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator
    SmartDevice livingRoom = {"Living Room", 0.0, 0.0, 0};
    SmartDevice bedroom = {"Bedroom", 0.0, 0.0, 0};
    
    // Simulating readings in a loop
    for (int i = 0; i < 10; i++) {
        printf("\n--- Iteration %d ---\n", i + 1);
        
        // Generate random readings
        livingRoom.temperature = generateRandomTemperature();
        livingRoom.humidity = generateRandomHumidity();
        livingRoom.motionDetected = generateRandomMotion();
        
        bedroom.temperature = generateRandomTemperature();
        bedroom.humidity = generateRandomHumidity();
        bedroom.motionDetected = generateRandomMotion();
        
        // Check the readings for both rooms
        checkDeviceReadings(&livingRoom);
        checkDeviceReadings(&bedroom);
        
        // Simulate a short delay between checks
        printf("Waiting for the next observation...\n");
        for (volatile long j = 0; j < 100000000; j++) {} // Simple delay loop
    }
    
    printf("Investigation complete! Remember, it's in the details where you find the truth!\n");
    return 0;
}