//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
    int weight;
    int is_lost;
} Bag;

typedef struct {
    Bag bags[MAX_BAGS];
    int count;
} BaggageCarousel;

void initializeCarousel(BaggageCarousel *carousel) {
    carousel->count = 0;
}

void addBag(BaggageCarousel *carousel, const char *name, int id, int weight) {
    if (carousel->count < MAX_BAGS) {
        strcpy(carousel->bags[carousel->count].name, name);
        carousel->bags[carousel->count].id = id;
        carousel->bags[carousel->count].weight = weight;
        carousel->bags[carousel->count].is_lost = 0;
        carousel->count++;
        printf("A lovely bag named '%s' has arrived, embracing its moment! (ID: %d, Weight: %dkg)\n",
               name, id, weight);
    } else {
        printf("Oh dear! The baggage carousel is full of affection and can't accept more bags.\n");
    }
}

void retrieveBag(BaggageCarousel *carousel, int id) {
    for (int i = 0; i < carousel->count; i++) {
        if (carousel->bags[i].id == id) {
            carousel->bags[i].is_lost = 1;
            printf("The enchanting bag '%s' (ID: %d) has now found its way into a beautiful tender embrace.\n",
                   carousel->bags[i].name, id);
            return;
        }
    }
    printf("Alas, the bag with ID %d is lost in the mist of time and space.\n", id);
}

void declareLostBags(const BaggageCarousel *carousel) {
    printf("\nLost Bags Declaration:\n");
    for (int i = 0; i < carousel->count; i++) {
        if (carousel->bags[i].is_lost) {
            printf("The forlorn bag '%s' (ID: %d) longs to be reunited with its love.\n",
                   carousel->bags[i].name, carousel->bags[i].id);
        }
    }
}

void simulateBaggageProcess(BaggageCarousel *carousel) {
    srand(time(NULL));
    const char *bag_names[] = {"Valentine", "Cherish", "Tango", "Euphoria", "Destiny", "Serenade", "Whisper", "Amore"};
    int bag_count = sizeof(bag_names) / sizeof(bag_names[0]);

    for (int i = 1; i <= 10; i++) {
        const char *name = bag_names[rand() % bag_count];
        int weight = rand() % 50 + 1;  // Random weight between 1 and 50 kg
        addBag(carousel, name, i, weight);
    }

    for (int i = 1; i <= 5; i++) {
        retrieveBag(carousel, rand() % 10 + 1);  // Randomly retrieve bags by ID
    }
}

int main() {
    BaggageCarousel carousel;
    initializeCarousel(&carousel);
    
    printf("Welcome to the Baggage Carousel of Love!\n");
    printf("Where every bag carries a story, a sentiment, and a journey of the heart.\n\n");
    
    simulateBaggageProcess(&carousel);
    declareLostBags(&carousel);
    
    printf("\nThank you for joining our journey of affection!\nEvery bag is waiting gracefully to be whisked away or to embrace its soulmate once again.\n");
    
    return 0;
}