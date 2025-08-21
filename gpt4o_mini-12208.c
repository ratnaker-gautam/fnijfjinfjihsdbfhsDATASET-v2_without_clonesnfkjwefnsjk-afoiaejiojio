//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Function prototypes
void displayMenu();
void getTemperature(float *temp);
void alertUser(float temp);

#define ALERT_THRESHOLD_HIGH 75.0
#define ALERT_THRESHOLD_LOW 32.0
#define TEMPERATURE_SAMPLE_COUNT 10

int main() {
    float temp = 0.0;
    char choice;

    printf("\n");
    printf("########## Temperature Monitor ##########\n");
    printf("##### A Retro Style Temperature Monitor #####\n");
    printf("###########################################\n");

    while (1) {
        displayMenu();
        printf("Select an option (1-3): ");
        choice = getchar();
        getchar();  // consume newline character
        
        switch (choice) {
            case '1':
                getTemperature(&temp);
                break;
            case '2':
                alertUser(temp);
                break;
            case '3':
                printf("Exiting program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
        
        printf("Press Enter to continue...");
        getchar();  // Wait for user input to continue
        printf("\n");
    }

    return 0;
}

void displayMenu() {
    printf("----- Menu -----\n");
    printf("1. Get Current Temperature\n");
    printf("2. Check for Alerts\n");
    printf("3. Exit\n");
}

void getTemperature(float *temp) {
    // Simulate getting a temperature reading
    srand(time(NULL));  // Seed random number generator with current time
    *temp = (float)(rand() % 100);  // Simulated temperature in range [0, 99]

    printf("Current Temperature: %.2f°F\n", *temp);
}

void alertUser(float temp) {
    if (temp > ALERT_THRESHOLD_HIGH) {
        printf("ALERT! Temperature is HIGH: %.2f°F. Please take action!\n", temp);
    } else if (temp < ALERT_THRESHOLD_LOW) {
        printf("ALERT! Temperature is LOW: %.2f°F. Please take action!\n", temp);
    } else {
        printf("Temperature is normal: %.2f°F. All systems normal.\n", temp);
    }
}