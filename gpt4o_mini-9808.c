//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_BAGS 10
#define MAX_DELAY 5

typedef struct Bag {
    int id;
    int delay; // Delay before being handled
} Bag;

void simulateBaggageHandling(Bag bags[], int num_bags) {
    printf("\n=== Baggage Handling Simulation ===\n");

    for (int i = 0; i < num_bags; i++) {
        printf("Bag ID: %d is getting ready for handling...\n", bags[i].id);
        sleep(bags[i].delay); // Simulating delay
        printf("Bag ID: %d has finally been handled after %d seconds!\n", bags[i].id, bags[i].delay);
    }

    printf("\nAll bags have been handled! Now, where's the luggage carousel?\n");
}

void initializeBags(Bag bags[], int num_bags) {
    srand(time(NULL));

    for (int i = 0; i < num_bags; i++) {
        bags[i].id = i + 1;
        bags[i].delay = rand() % (MAX_DELAY + 1); // Random delay between 0 and MAX_DELAY seconds
    }
}

int main() {
    int num_bags = MAX_BAGS;
    Bag bags[MAX_BAGS];

    initializeBags(bags, num_bags);
    simulateBaggageHandling(bags, num_bags);

    // The happy conclusion
    printf("\n=== Baggage Handling completed successfully! ===\n");
    printf("Thank you for choosing our luggage service; next time, we'll try to avoid the runaway bags!\n");

    // Awkward moment where the bags start chatting
    printf("\n=== Meanwhile, in the carousel lounge... ===\n");
    for (int i = 0; i < num_bags; i++) {
        printf("Bag ID: %d: Yo, did you hear? Greg the suitcase got sent to Hawaii by mistake!\n", bags[i].id);
    }

    printf("Bag ID: 3: I told you, they never check our ID!\n");
    printf("Bag ID: 5: Maybe we should start a travel blog!\n");
    printf("Bag ID: 7: We could write a bestseller: \"How to escape the carousel - A Bag's Journey\"\n");
    printf("Bag ID: 1: But nobody would believe a word we say!\n");
    printf("Bag ID: 4: That's because we don't even have arms to write with!\n");

    printf("\n=== End of Baggage Handling Simulation ===\n");
    return 0;
}