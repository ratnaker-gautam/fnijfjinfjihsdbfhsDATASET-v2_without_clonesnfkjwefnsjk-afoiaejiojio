//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

// Constants
#define MAX_BAGS 5
#define MAX_BAG_NAME_LENGTH 30

// Structure to represent a baggage item
typedef struct {
    char name[MAX_BAG_NAME_LENGTH];
    int id;
} Bag;

// Global variables for baggage storage
Bag baggageStorage[MAX_BAGS];
int bagCount = 0;

// Function prototypes
void checkInBaggage(const char *bagName);
void loadBaggage();
void unloadBaggage();
void displayBaggage();

int main() {
    char input[MAX_BAG_NAME_LENGTH];
    
    printf("Welcome to the Airport Baggage Handling System\n");

    while (1) {
        printf("\nOptions:\n");
        printf("1. Check In Baggage\n");
        printf("2. Load Baggage\n");
        printf("3. Unload Baggage\n");
        printf("4. Display Baggage\n");
        printf("5. Exit\n");
        printf("Select an option (1-5): ");
        fgets(input, sizeof(input), stdin);
        int option = atoi(input);

        switch (option) {
            case 1:
                printf("Enter baggage name: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0;  // Remove newline character
                checkInBaggage(input);
                break;
            case 2:
                loadBaggage();
                break;
            case 3:
                unloadBaggage();
                break;
            case 4:
                displayBaggage();
                break;
            case 5:
                printf("Exiting the Baggage Handling System...\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}

void checkInBaggage(const char *bagName) {
    if (bagCount >= MAX_BAGS) {
        printf("Baggage storage full. Cannot check in more bags.\n");
        return;
    }
    Bag newBag;
    snprintf(newBag.name, sizeof(newBag.name), "%s", bagName);
    newBag.id = bagCount + 1;

    baggageStorage[bagCount] = newBag;
    bagCount++;
    printf("Checked in baggage: %s (ID: %d)\n", newBag.name, newBag.id);
}

void loadBaggage() {
    if (bagCount == 0) {
        printf("No baggage available to load.\n");
        return;
    }
    printf("Loading baggage...\n");
    for (int i = 0; i < bagCount; i++) {
        printf("Loading: %s (ID: %d)\n", baggageStorage[i].name, baggageStorage[i].id);
        sleep(1); // Simulate time taken to load each bag
    }
    printf("All baggage loaded successfully.\n");
}

void unloadBaggage() {
    if (bagCount == 0) {
        printf("No baggage available to unload.\n");
        return;
    }
    printf("Unloading baggage...\n");
    for (int i = 0; i < bagCount; i++) {
        printf("Unloading: %s (ID: %d)\n", baggageStorage[i].name, baggageStorage[i].id);
        sleep(1); // Simulate time taken to unload each bag
    }
    printf("All baggage unloaded successfully.\n");
}

void displayBaggage() {
    if (bagCount == 0) {
        printf("No baggage in storage.\n");
        return;
    }
    printf("Baggage currently in storage:\n");
    for (int i = 0; i < bagCount; i++) {
        printf("ID: %d, Name: %s\n", baggageStorage[i].id, baggageStorage[i].name);
    }
}