//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    char destination[20];
} Bag;

Bag bags[NUM_BAGS];
int carousel_count[NUM_CAROUSELS] = {0};

void generate_bags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Carousel %d", rand() % NUM_CAROUSELS + 1);
    }
}

void sort_bags(int (*compare)(const void *, const void *), int carousel_index) {
    qsort(bags, NUM_BAGS, sizeof(Bag), compare);
    for (int i = 0; i < NUM_BAGS; i++) {
        if (strcmp(bags[i].destination, "Carousel 1") == 0) {
            bags[i].destination[10] = '1' + carousel_index;
        } else if (strcmp(bags[i].destination, "Carousel 2") == 0) {
            bags[i].destination[9] = '2' + carousel_index;
        }
    }
}

int compare_destinations(const void *a, const void *b) {
    return strcmp(((Bag *)a)->destination, ((Bag *)b)->destination);
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d: %s\n", bags[i].id, bags[i].destination);
    }
}

int main() {
    generate_bags();
    sort_bags(compare_destinations, 1);
    print_bags();
    return 0;
}