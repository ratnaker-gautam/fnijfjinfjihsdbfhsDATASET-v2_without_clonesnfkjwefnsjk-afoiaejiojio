//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: romantic
#include <stdio.h>
#include <unistd.h> // To use sleep function
#include <stdlib.h> // To use system function

// A symbol of love in the realm of temperature
#define TEMPERATURE_THRESHOLD 30 // The warmth of your affection
#define SLEEP_INTERVAL 5 // How long will we wait in anticipation

// A function to retrieve temperature from a charming little sensor
float read_temperature_sensor() {
    // In a romantic twist, imagine this returns a temperature that fluctuates like our emotions
    // Simulate by returning a temperature between 25.0 to 35.0 degrees Celsius
    return (25.0 + (rand() % 100) / 10.0);
}

// A function to check if the temperature is too hot for our love
void check_temperature(float temperature) {
    if (temperature > TEMPERATURE_THRESHOLD) {
        printf("Oh darling! The temperature is too hot at %.1f°C. Let's cool it down with some ice cream!\n", temperature);
    } else {
        printf("The temperature is a sweet %.1f°C. Just perfect for a romantic evening!\n", temperature);
    }
}

// A poetic function that embraces the cycle of checking the temperature
void monitor_temperature() {
    printf("Starting our romantic temperature monitoring...\n");
    printf("Let's ensure our love is kept at the perfect warmth...\n");

    while (1) {
        float current_temperature = read_temperature_sensor();
        check_temperature(current_temperature);
        printf("Waiting for the next heartbeat...\n");

        // Sleep for a moment, just like the pause in a soft, romantic conversation
        sleep(SLEEP_INTERVAL);
    }
}

// The main function that brings our love to life
int main() {
    // To add a little flair, let's create a beautiful banner for our monitor
    printf("***********************************\n");
    printf("*     Welcome to Temperature      *\n");
    printf("*        Love Monitor             *\n");
    printf("***********************************\n\n");

    // Fetch a seed for randomness to ensure unique temperature readings
    srand(time(NULL));

    // Start monitoring the temperature
    monitor_temperature();

    return 0; // Always exit gracefully, just like a well-timed kiss
}