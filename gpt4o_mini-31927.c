//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Function to simulate reading temperature from a sensor
float read_temperature() {
    // Generate a random float between -10 and 50
    return ((float)(rand() % 600) / 10.0) - 10.0;
}

// Function to check if the temperature is in a safe range
void check_temperature(float temp) {
    if (temp < 0) {
        printf("⚠️ Alert! It's freezing cold: %.2f°C\n", temp);
    } else if (temp < 15) {
        printf("🌡️ Caution! It's quite chilly: %.2f°C\n", temp);
    } else if (temp > 35) {
        printf("☀️ Hot! Stay hydrated: %.2f°C\n", temp);
    } else {
        printf("🌼 All is well: %.2f°C\n", temp);
    }
}

// Function for the temperature monitoring loop
void monitor_temperature() {
    float current_temp;
    char* puzzle_offer;
    
    while (1) {
        current_temp = read_temperature(); // Fetch temperature
        check_temperature(current_temp); // Assess temperature

        // Offering a puzzle every 5 readings
        if ((int)current_temp % 5 == 0) {
            puzzle_offer = "Solve this: What has keys but can't open locks?";
            printf("🧩 Puzzle Time! %s\n", puzzle_offer);
        }

        sleep(1); // Wait for 1 second before the next reading
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("🌡️ Welcome to the C Temperature Monitor! 🌡️\n");
    printf("I'm here to keep you informed about the temperature.\n");
    printf("Let's see how our world is heating or cooling.\n\n");

    monitor_temperature(); // Start monitoring the temperature

    return 0; // Return from the main function
}