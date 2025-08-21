//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
} Baggage;

void displayWelcome() {
    printf("*************************************\n");
    printf("   Welcome to the Happy Baggage Bay  \n");
    printf("*************************************\n");
}

void displayBaggage(Baggage *baggage, int count) {
    printf("Currently processing the following bags:\n");
    for (int i = 0; i < count; i++) {
        printf("Bag ID: %d | Bag Name: %s\n", baggage[i].id, baggage[i].name);
    }
}

void happyMessage(const char* message) {
    printf("\n🎉 %s 🎉\n\n", message);
}

void processBaggage(Baggage *baggage, int count) {
    for (int i = 0; i < count; i++) {
        happyMessage("Baggage is on its way to the happy carousel!");
        // Simulate processing time
        sleep(1);
    }
}

void generateRandomBaggage(Baggage *baggage, int count) {
    const char *sampleNames[] = {
        "Teddy Bear", "Sandy The Shovel", "Mamma's Quilt", "John's Sneakers", 
        "Auntie's Special Hat", "Sammy's Surfboard", "Grandpa's Books"
    };

    for (int i = 0; i < count; i++) {
        baggage[i].id = i + 1;
        strcpy(baggage[i].name, sampleNames[rand() % 7]);
    }
}

void countdown(int seconds) {
    for (int i = seconds; i > 0; i--) {
        printf("Starting in %d seconds...\n", i);
        sleep(1);
    }
}

int main() {
    srand(time(NULL));
    displayWelcome();

    Baggage baggage[MAX_BAGS];
    int baggageCount = rand() % MAX_BAGS + 1; // Randomize number of bags from 1 to MAX_BAGS

    generateRandomBaggage(baggage, baggageCount);
    displayBaggage(baggage, baggageCount);

    countdown(3);

    printf("All bags are now processing...\n");
    processBaggage(baggage, baggageCount);

    happyMessage("All bags handled successfully! 🥳 Enjoy your journey!");
    return 0;
}