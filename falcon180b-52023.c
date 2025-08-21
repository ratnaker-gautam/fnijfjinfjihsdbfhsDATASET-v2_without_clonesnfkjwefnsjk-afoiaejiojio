//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 1 // in units of 10kg

typedef struct {
    int id;
    int destination;
    int weight; // in units of 10kg
    int carousel; // -1 if not assigned yet
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];
int num_bags_per_carousel[NUM_CAROUSELS];

void generate_bags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].weight = rand() % 10 + 1; // between 1 and 10 units of 10kg
    }
}

void assign_carousels() {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == -1) {
            int j;
            for (j = 0; j < NUM_CAROUSELS; j++) {
                if (num_bags_per_carousel[j] < 10) {
                    bags[i].carousel = j;
                    carousels[j] += bags[i].weight;
                    num_bags_per_carousel[j]++;
                    break;
                }
            }
            if (j == NUM_CAROUSELS) {
                printf("Bag %d could not be assigned to a carousel.\n", bags[i].id);
            }
        }
    }
}

void print_bags_on_carousel(int carousel) {
    int total_weight = 0;
    printf("Bags on carousel %d:\n", carousel);
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == carousel) {
            printf("  Bag %d (%dkg) -> %d\n", bags[i].id, bags[i].weight, bags[i].destination);
            total_weight += bags[i].weight;
        }
    }
    printf("  Total weight: %dkg\n", total_weight);
}

int main() {
    generate_bags();
    assign_carousels();

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d:\n", i + 1);
        print_bags_on_carousel(i);
    }

    return 0;
}