//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 20
#define NUM_CAROUSELS 5

typedef struct {
    int destination;
    int carousel;
    int time;
} Baggage;

void init_baggage(Baggage *baggage, int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        baggage[i].destination = rand() % NUM_DESTINATIONS;
        baggage[i].carousel = rand() % NUM_CAROUSELS;
        baggage[i].time = rand() % 100;
    }
}

void print_baggage(Baggage *baggage, int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        printf("Baggage %d: Destination %d, Carousel %d, Time %d\n", i, baggage[i].destination, baggage[i].carousel, baggage[i].time);
    }
}

void sort_baggage(Baggage *baggage, int num_bags, int (*compar)(const void *, const void *)) {
    qsort(baggage, num_bags, sizeof(Baggage), compar);
}

int compare_time(const void *a, const void *b) {
    Baggage *baggage_a = (Baggage *)a;
    Baggage *baggage_b = (Baggage *)b;

    return baggage_a->time - baggage_b->time;
}

void handle_baggage(Baggage *baggage, int num_bags) {
    printf("Handling %d pieces of baggage...\n", num_bags);
    sort_baggage(baggage, num_bags, compare_time);

    for (int i = 0; i < num_bags; i++) {
        printf("Baggage %d is being loaded onto Carousel %d...\n", i, baggage[i].carousel);
        sleep(baggage[i].time);
        printf("Baggage %d has been loaded onto Carousel %d.\n", i, baggage[i].carousel);
    }
}

int main() {
    srand(time(NULL));

    Baggage baggage[NUM_BAGS];
    init_baggage(baggage, NUM_BAGS);
    print_baggage(baggage, NUM_BAGS);

    handle_baggage(baggage, NUM_BAGS);

    return 0;
}