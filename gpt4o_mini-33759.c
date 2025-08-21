//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_DELAY 5

typedef struct {
    int id;
    char destination[30];
    int delay; // in seconds
} Baggage;

typedef struct {
    Baggage bags[MAX_BAGS];
    int count;
} BaggageHandler;

// Function prototypes
void initializeHandler(BaggageHandler *handler);
void addBaggage(BaggageHandler *handler, int id, const char *destination);
void simulateProcessing(BaggageHandler *handler);
void showBaggage(BaggageHandler *handler);
void delay(int seconds);
void printMysteryMessage();

int main() {
    BaggageHandler handler;
    initializeHandler(&handler);

    // Puzzle for user
    printMysteryMessage();

    // Baggage arrivals
    addBaggage(&handler, 1, "New York");
    addBaggage(&handler, 2, "Los Angeles");
    addBaggage(&handler, 3, "San Francisco");
    addBaggage(&handler, 4, "Chicago");
    addBaggage(&handler, 5, "Miami");

    // Show all baggage
    showBaggage(&handler);
    
    // Start the simulation
    simulateProcessing(&handler);

    return 0;
}

void initializeHandler(BaggageHandler *handler) {
    handler->count = 0;
}

void addBaggage(BaggageHandler *handler, int id, const char *destination) {
    if (handler->count < MAX_BAGS) {
        handler->bags[handler->count].id = id;
        strncpy(handler->bags[handler->count].destination, destination, sizeof(handler->bags[handler->count].destination) - 1);
        handler->bags[handler->count].destination[sizeof(handler->bags[handler->count].destination) - 1] = '\0';
        handler->bags[handler->count].delay = rand() % MAX_DELAY; // Random delay
        handler->count++;
    } else {
        printf("Baggage handler is full!\n");
    }
}

void simulateProcessing(BaggageHandler *handler) {
    printf("\nStarting baggage processing...\n");

    for (int i = 0; i < handler->count; i++) {
        printf("Processing baggage ID: %d for %s with a delay of %d seconds.\n", 
                handler->bags[i].id, handler->bags[i].destination, handler->bags[i].delay);
        delay(handler->bags[i].delay);
        printf("Baggage ID: %d has been processed successfully!\n", handler->bags[i].id);
    }

    printf("\nAll baggage processed!\n");
}

void delay(int seconds) {
    clock_t endwait;
    endwait = clock() + seconds * CLOCKS_PER_SEC;
    while (clock() < endwait)
        ;
}

void showBaggage(BaggageHandler *handler) {
    printf("\nList of baggage:\n");
    for (int i = 0; i < handler->count; i++) {
        printf("Baggage ID: %d, Destination: %s\n", handler->bags[i].id, handler->bags[i].destination);
    }
}

void printMysteryMessage() {
    printf("Welcome to the Puzzle of Baggage Handling!\n");
    printf("Let us embark on a journey with our bags...\n");
    printf("But beware! Each bag has its own delay. Can you solve the puzzle in time?\n\n");
}