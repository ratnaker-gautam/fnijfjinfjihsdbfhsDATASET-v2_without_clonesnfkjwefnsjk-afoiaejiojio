//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 100
#define BAG_ID_LEN 10
#define POLL_INTERVAL 200 // milliseconds

typedef struct {
    char id[BAG_ID_LEN];
    int weight; // in kg
    int processing_time; // in seconds
    char status[20]; // e.g., "Waiting", "Processing", "Delivered"
} Bag;

void initializeBag(Bag* bag, const char* id) {
    strncpy(bag->id, id, BAG_ID_LEN);
    bag->weight = rand() % 30 + 1; // Random weight between 1 and 30 kg
    bag->processing_time = rand() % 5 + 1; // Random processing time between 1 and 5 seconds
    strcpy(bag->status, "Waiting");
}

void processBag(Bag* bag) {
    strcpy(bag->status, "Processing");
    printf("Processing bag %s (Weight: %d kg, Processing Time: %d s)...\n", bag->id, bag->weight, bag->processing_time);
    sleep(bag->processing_time); // Simulate processing time
    strcpy(bag->status, "Delivered");
    printf("Bag %s has been delivered!\n", bag->id);
}

void displayBags(Bag bags[], int count) {
    printf("\nCurrent Bags Status:\n");
    printf("----------------------------------------------------------\n");
    printf("| Bag ID     | Weight (kg) | Processing Time (s) | Status       |\n");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-10s | %-11d | %-19d | %-12s |\n", bags[i].id, bags[i].weight, bags[i].processing_time, bags[i].status);
    }
    printf("----------------------------------------------------------\n");
}

int main() {
    srand(time(NULL)); // seed for random number generation
    Bag bags[MAX_BAGS];
    int bagCount = 0;
    char choice;

    do {
        if (bagCount < MAX_BAGS) {
            char bagId[BAG_ID_LEN];
            sprintf(bagId, "BAG-%03d", bagCount + 1);
            initializeBag(&bags[bagCount], bagId);
            bagCount++;
            printf("New bag %s has arrived!\n", bagId);
        } else {
            printf("Maximum bag limit reached. Can't add more bags!\n");
        }
        
        displayBags(bags, bagCount);
        
        for (int i = 0; i < bagCount; i++) {
            if (strcmp(bags[i].status, "Waiting") == 0) {
                processBag(&bags[i]);
            }
        }

        printf("Do you want to add a new bag? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');

    printf("Simulation ended. Final status of all bags:\n");
    displayBags(bags, bagCount);

    return 0;
}