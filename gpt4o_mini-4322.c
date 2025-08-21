//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TIME_TRAVELERS 10
#define MAX_YEARS 5000
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int year;
    int dimension;
} TimeTraveler;

TimeTraveler travelers[MAX_TIME_TRAVELERS];
int travelerCount = 0;

void greetUser() {
    printf("Welcome to the C Time Travel Simulator!\n");
    printf("Prepare to embark on a journey through time and space.\n");
}

void addTraveler(const char *name, int year, int dimension) {
    if(travelerCount >= MAX_TIME_TRAVELERS) {
        printf("Traveler limit reached!\n");
        return;
    }
    
    strncpy(travelers[travelerCount].name, name, MAX_NAME_LENGTH);
    travelers[travelerCount].year = year;
    travelers[travelerCount].dimension = dimension;
    travelerCount++;
    
    printf("New Time Traveler Added: %s, Year: %d, Dimension: %d\n", name, year, dimension);
}

void travelThroughTime(int travelerIndex) {
    if(travelerIndex < 0 || travelerIndex >= travelerCount) {
        printf("Invalid Time Traveler Index!\n");
        return;
    }

    TimeTraveler *traveler = &travelers[travelerIndex];
    printf("Time Traveling...\n");
    
    // Perform time travel simulation
    srand(time(NULL) + travelerIndex); // unique seed for randomness
    int yearsToJump = rand() % 500 + 1; // jump between 1 to 500 years
    traveler->year += yearsToJump;
    
    printf("%s has traveled %d years into the future!\n", traveler->name, yearsToJump);
    printf("Current Year in the Temporal Dimension: %d (Dimension: %d)\n\n", traveler->year, traveler->dimension);
}

void displayTravelers() {
    printf("\n=== List of Time Travelers ===\n");
    for(int i = 0; i < travelerCount; i++) {
        printf("Traveler %d: Name: %s, Year: %d, Dimension: %d\n", i + 1, travelers[i].name, travelers[i].year, travelers[i].dimension);
    }
    printf("==============================\n");
}

void manipulateTime(int travelerIndex, int yearOffset) {
    if(travelerIndex < 0 || travelerIndex >= travelerCount) {
        printf("Invalid Time Traveler Index!\n");
        return;
    }

    TimeTraveler *traveler = &travelers[travelerIndex];
    traveler->year += yearOffset;

    printf("%s has adjusted their timeline by %d years!\n", traveler->name, yearOffset);
    printf("Adjusting year to: %d (Dimension: %d)\n\n", traveler->year, traveler->dimension);
}

void shuffleTravelers() {
    if (travelerCount < 2) {
        printf("Not enough travelers to shuffle!\n");
        return;
    }

    for(int i = 0; i < travelerCount; i++) {
        int j = rand() % travelerCount;
        TimeTraveler temp = travelers[i];
        travelers[i] = travelers[j];
        travelers[j] = temp;
    }

    printf("The Time Travelers have been shuffled through dimensions!\n\n");
}

int main() {
    greetUser();
    
    addTraveler("Alice", 2023, 1);
    addTraveler("Bob", 1999, 2);
    addTraveler("Charlie", 1776, 3);
    addTraveler("Diana", 2050, 4);

    int choice;
    
    while(1) {
        printf("\n--- Menu ---\n");
        printf("1. Display Travelers\n");
        printf("2. Travel Through Time\n");
        printf("3. Manipulate Time\n");
        printf("4. Shuffle Travelers\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                displayTravelers();
                break;
            case 2: {
                int index;
                printf("Enter the traveler index (1-%d): ", travelerCount);
                scanf("%d", &index);
                travelThroughTime(index - 1);
                break;
            }
            case 3: {
                int index, yearOffset;
                printf("Enter the traveler index (1-%d): ", travelerCount);
                scanf("%d", &index);
                printf("Enter year offset: ");
                scanf("%d", &yearOffset);
                manipulateTime(index - 1, yearOffset);
                break;
            }
            case 4:
                shuffleTravelers();
                break;
            case 5:
                printf("Exiting the Time Travel Simulator. Safe travels!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}