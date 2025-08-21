//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 100
#define MIN_TEMP -30
#define TEMPERATURE_CHECK_INTERVAL 5 // in seconds

// A noble structure signifying the realm of temperatures
typedef struct {
    char lordOrLady[20];
    int currentTemp;
} TemperatureMonitor;

// Function to bestow a greeting for the temperature monitoring
void greetTheNoble() {
    printf("Hark! A most noble temperature monitor shall commence its work!\n\n");
}

// Function to similate the gathering of temperature from the realms
int gatherTemperature() {
    return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Function to present the current state of temperature
void presentTemperature(TemperatureMonitor *monitor) {
    printf("Noble %s,\nThe current temperature in thine realm is: %d°C\n", monitor->lordOrLady, monitor->currentTemp);
    if (monitor->currentTemp > 30) {
        printf("Beware! 'Tis a hot day in the realm!\n\n");
    } else if (monitor->currentTemp < 0) {
        printf("Brrr! The winter chill bites hard!\n\n");
    } else {
        printf("The weather is fair on this fine day.\n\n");
    }
}

// Function to wait a spell and update the time to gather new temperature
void waitForNextCheck() {
    for (int i = TEMPERATURE_CHECK_INTERVAL; i > 0; --i) {
        printf("Waiting for %d seconds...\n", i);
        sleep(1);
    }
}

int main() {
    // Initialize the kingdom of temperatures
    srand(time(NULL)); // Seed the random number generator

    TemperatureMonitor lordTempMonitor = {"Lord of the Frozen Lake", 0};

    greetTheNoble();

    while (1) {
        // Gather the temperature from the kingdom
        lordTempMonitor.currentTemp = gatherTemperature();
        presentTemperature(&lordTempMonitor);
        waitForNextCheck();
    }

    return 0; // The noble journey ends
}