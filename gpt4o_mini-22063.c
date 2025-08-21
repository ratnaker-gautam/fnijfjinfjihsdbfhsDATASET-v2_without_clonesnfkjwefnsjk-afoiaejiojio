//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_YEARS 3000
#define MIN_YEARS 1000
#define MAX_TRAVELS 5

// Structure to hold time travel data
typedef struct {
    int year;
    char destination[50];
} TimeTravel;

// Function prototypes
void displayTravelOptions();
void travelToYear(int year);
int randomYear();

int main() {
    // Seed for random number generation
    srand(time(NULL));

    // Array to store time travel destinations
    TimeTravel travels[MAX_TRAVELS];
    int travelCount = 0;

    printf("Welcome to the C Time Travel Simulator!\n");
    printf("Get ready to embark on a thrilling adventure through time!\n");

    while (travelCount < MAX_TRAVELS) {
        int year = randomYear();
        travelToYear(year);

        printf("\nDo you want to travel to the year %d? (yes/no): ", year);
        
        char response[4];
        scanf("%3s", response);
        if (response[0] == 'y' || response[0] == 'Y') {
            // Store the travel data
            travels[travelCount].year = year;
            snprintf(travels[travelCount].destination, sizeof(travels[travelCount].destination), "Year %d", year);
            travelCount++;
            printf("Fantastic! You have successfully traveled to %s!\n", travels[travelCount - 1].destination);
        } else {
            printf("No worries! Let's try another year!\n");
        }
        
        // Display travel options after a few travels
        if (travelCount > 1) {
            displayTravelOptions();
        }
        
        // Give the user a choice to continue or stop traveling
        if (travelCount < MAX_TRAVELS) {
            printf("Do you want to travel again? (yes/no): ");
            scanf("%3s", response);
            if (response[0] == 'n' || response[0] == 'N') {
                break;
            }
        }
    }

    // Completion of travels
    printf("\nYou have traveled to the following years:\n");
    for (int i = 0; i < travelCount; i++) {
        printf("- %s\n", travels[i].destination);
    }
    printf("Thank you for using the Time Travel Simulator! Come back soon for more adventures!\n");

    return 0;
}

// Function to display available travel options
void displayTravelOptions() {
    printf("\nYou can visit these historic eras:\n");
    printf("1. The Dawn of Civilization\n");
    printf("2. The Age of Exploration\n");
    printf("3. The Industrial Revolution\n");
    printf("4. The 1960s Space Race\n");
    printf("5. The Future: Year 3000!\n");
}

// Function to simulate time travel to a specific year
void travelToYear(int year) {
    printf("Engaging time engine...\n");
    printf("Calculating trajectory to the year %d...\n", year);
    printf("Warp speed in 3... 2... 1...\n");
    printf("Traveling through the time vortex...\n");
    printf("Arrival confirmed in the year %d!\n", year);
}

// Function to generate a random year for time travel
int randomYear() {
    return (rand() % (MAX_YEARS - MIN_YEARS + 1)) + MIN_YEARS;
}