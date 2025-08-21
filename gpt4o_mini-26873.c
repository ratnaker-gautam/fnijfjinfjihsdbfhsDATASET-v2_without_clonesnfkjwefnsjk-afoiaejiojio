//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to simulate temperature reading
float getTemperature() {
    // Generate random temperatures between -10 and 50 degrees Celsius
    return ((float)(rand() % 600) / 10.0) - 10.0;
}

// Function to check the temperature range and provide alerts
void checkTemperature(float temperature) {
    if (temperature < 0) {
        printf("❄️ Warning: Freezing Alert! Current temperature: %.1f°C\n", temperature);
    } else if (temperature < 15) {
        printf("🧊 Chilly conditions! Current temperature: %.1f°C\n", temperature);
    } else if (temperature < 30) {
        printf("✅ Comfortable temperature! Current temperature: %.1f°C\n", temperature);
    } else if (temperature < 40) {
        printf("🔥 Getting hot! Current temperature: %.1f°C\n", temperature);
    } else {
        printf("💥 Extreme Heat Alert! Current temperature: %.1f°C\n", temperature);
    }
}

// Function to display how many readings have exceeded thresholds
void displayHistories(float temperatures[], int size) {
    int coldCount = 0, whichCount = 0, comfyCount = 0, hotCount = 0, extremeCount = 0;

    for (int i = 0; i < size; i++) {
        if (temperatures[i] < 0) coldCount++;
        else if (temperatures[i] < 15) whichCount++;
        else if (temperatures[i] < 30) comfyCount++;
        else if (temperatures[i] < 40) hotCount++;
        else extremeCount++;
    }

    printf("\n📊 Temperature History Summary:\n");
    printf("❄️ Freezing Alerts: %d\n", coldCount);
    printf("🧊 Chilly Alerts: %d\n", whichCount);
    printf("✅ Comfortable: %d\n", comfyCount);
    printf("🔥 Hot Alerts: %d\n", hotCount);
    printf("💥 Extreme Heat Alerts: %d\n", extremeCount);
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    const int MAX_READINGS = 20; // Max readings we will simulate
    float temperatures[MAX_READINGS];

    printf("🌡️ Welcome to the Temperature Monitor! 🌡️\n");

    for (int i = 0; i < MAX_READINGS; i++) {
        temperatures[i] = getTemperature();
        printf("Reading %d: Temperature is %.1f°C\n", i + 1, temperatures[i]);
        
        // Check the current reading for alerts
        checkTemperature(temperatures[i]);
        
        // Simulate a wait time
        sleep(1);
    }
    
    // Display temperature history
    displayHistories(temperatures, MAX_READINGS);
    
    printf("🎉 Thank you for using the Temperature Monitor! Stay aware of the weather! 🎉\n");

    return 0;
}