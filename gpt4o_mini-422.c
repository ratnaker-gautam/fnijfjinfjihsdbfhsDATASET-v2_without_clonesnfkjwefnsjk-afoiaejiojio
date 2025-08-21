//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BAGS 100
#define MAX_BAGGAGE_CLAIMS 10
#define MAX_BAGGAGE_HANDLERS 5

typedef struct {
    int id;
    char owner[50];
    char destination[30];
    int timeArrived; // Time when the baggage arrives at airport
} Baggage;

typedef struct {
    Baggage bags[MAX_BAGS];
    int count;
} BaggageQueue;

typedef struct {
    int handlerId;
    BaggageQueue bagQueue;
} BaggageHandler;

BaggageHandler handlers[MAX_BAGGAGE_HANDLERS];
int baggageClaimed[MAX_BAGGAGE_CLAIMS] = {0};

void initializeHandlers() {
    for (int i = 0; i < MAX_BAGGAGE_HANDLERS; i++) {
        handlers[i].handlerId = i + 1;
        handlers[i].bagQueue.count = 0;
        printf("Handler %d ready to roll!\n", handlers[i].handlerId);
    }
}

void addBaggage(int handlerId) {
    if (handlers[handlerId - 1].bagQueue.count >= MAX_BAGS) {
        printf("Handler %d is full, cannot accept more bags!\n", handlerId);
        return;
    }
    
    Baggage newBag;
    newBag.id = handlers[handlerId - 1].bagQueue.count + 1;
    
    printf("Enter owner's name: ");
    scanf("%s", newBag.owner);
    
    printf("Enter destination: ");
    scanf("%s", newBag.destination);
    
    newBag.timeArrived = time(NULL);
    
    handlers[handlerId - 1].bagQueue.bags[handlers[handlerId - 1].bagQueue.count] = newBag;
    handlers[handlerId - 1].bagQueue.count++;
    
    printf("Handler %d accepted baggage with ID %d!\n", handlerId, newBag.id);
}

void claimBaggage() {
    int bagId;
    printf("Enter baggage ID to claim: ");
    scanf("%d", &bagId);
    
    for (int i = 0; i < MAX_BAGGAGE_HANDLERS; i++) {
        for (int j = 0; j < handlers[i].bagQueue.count; j++) {
            if (handlers[i].bagQueue.bags[j].id == bagId) {
                printf("Baggage ID %d claimed by %s!\n", bagId, handlers[i].bagQueue.bags[j].owner);
                handlers[i].bagQueue.bags[j] = handlers[i].bagQueue.bags[--handlers[i].bagQueue.count];
                return;
            }
        }
    }
    
    printf("Baggage ID %d not found!\n", bagId);
}

void processBaggage() {
    for (int i = 0; i < MAX_BAGGAGE_HANDLERS; i++) {
        if (handlers[i].bagQueue.count > 0) {
            printf("Handler %d is processing baggage:\n", handlers[i].handlerId);
            for (int j = 0; j < handlers[i].bagQueue.count; j++) {
                printf("ID: %d, Owner: %s, Destination: %s\n", 
                    handlers[i].bagQueue.bags[j].id, 
                    handlers[i].bagQueue.bags[j].owner, 
                    handlers[i].bagQueue.bags[j].destination);
            }
        }
    }
}

void displayMenu() {
    printf("\n====== Baggage Handling System Menu ======\n");
    printf("1. Add Baggage\n");
    printf("2. Claim Baggage\n");
    printf("3. Process Baggage\n");
    printf("4. Exit\n");
    printf("===========================================\n");
}

int main() {
    srand(time(NULL));
    int choice;
    
    initializeHandlers();
    
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Choose Handler (1-%d): ", MAX_BAGGAGE_HANDLERS);
                int handlerId;
                scanf("%d", &handlerId);
                addBaggage(handlerId);
                break;
            
            case 2:
                claimBaggage();
                break;
            
            case 3:
                processBaggage();
                break;
            
            case 4:
                printf("Thank you for using the Baggage Handling System! Safe travels!\n");
                exit(0);
            
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}