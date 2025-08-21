//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 100

typedef struct {
    int id;
    char owner[50];
    int weight; // in kg
    char status[20]; // e.g., "Checked In", "In Transit", "Delivered"
} Baggage;

Baggage baggageList[MAX_BAGS];
int baggageCount = 0;

void addBaggage(int id, const char *owner, int weight, const char *status) {
    if (baggageCount >= MAX_BAGS) {
        printf("Error: Baggage limit reached.\n");
        return;
    }
    baggageList[baggageCount].id = id;
    strncpy(baggageList[baggageCount].owner, owner, sizeof(baggageList[baggageCount].owner) - 1);
    baggageList[baggageCount].weight = weight;
    strncpy(baggageList[baggageCount].status, status, sizeof(baggageList[baggageCount].status) - 1);
    baggageCount++;
    printf("Baggage ID %d added for owner %s.\n", id, owner);
}

void removeBaggage(int id) {
    for (int i = 0; i < baggageCount; i++) {
        if (baggageList[i].id == id) {
            printf("Baggage ID %d removed for owner %s.\n", id, baggageList[i].owner);
            for (int j = i; j < baggageCount - 1; j++) {
                baggageList[j] = baggageList[j + 1];
            }
            baggageCount--;
            return;
        }
    }
    printf("Error: Baggage ID %d not found.\n", id);
}

void updateBaggageStatus(int id, const char *newStatus) {
    for (int i = 0; i < baggageCount; i++) {
        if (baggageList[i].id == id) {
            strncpy(baggageList[i].status, newStatus, sizeof(baggageList[i].status) - 1);
            printf("Baggage ID %d status updated to %s.\n", id, newStatus);
            return;
        }
    }
    printf("Error: Baggage ID %d not found.\n", id);
}

void displayBaggage() {
    printf("Current Baggage List:\n");
    for (int i = 0; i < baggageCount; i++) {
        printf("ID: %d, Owner: %s, Weight: %d kg, Status: %s\n", 
               baggageList[i].id, baggageList[i].owner, 
               baggageList[i].weight, baggageList[i].status);
    }
}

int main() {
    srand(time(0)); // Seed for randomness
    addBaggage(1, "John Doe", 23, "Checked In");
    addBaggage(2, "Jane Smith", 30, "Checked In");
    addBaggage(3, "Alice Johnson", 15, "In Transit");

    displayBaggage();

    updateBaggageStatus(2, "In Transit");
    removeBaggage(1);
    
    displayBaggage();

    addBaggage(4, "Bob Brown", 25, "Delivered");
    addBaggage(5, "Charlie Black", 22, "Checked In");
    
    displayBaggage();

    // Simulate random updates
    for (int i = 0; i < 5; i++) {
        int randomBaggageID = rand() % 5 + 1; // random ID from 1 to 5
        int statusRandomizer = rand() % 3;
        const char *newStatus;
        switch (statusRandomizer) {
            case 0: newStatus = "In Transit"; break;
            case 1: newStatus = "Delivered"; break;
            case 2: newStatus = "Checked In"; break;
        }
        updateBaggageStatus(randomBaggageID, newStatus);
    }

    displayBaggage();
    
    return 0;
}