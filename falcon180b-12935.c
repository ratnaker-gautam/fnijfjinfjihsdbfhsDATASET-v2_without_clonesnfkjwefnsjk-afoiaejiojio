//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int flight_num;
    int carousel_num;
    int dest_city;
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;

void init_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].flight_num = rand() % NUM_FLIGHTS + 1;
        bags[i].carousel_num = rand() % NUM_CAROUSELS + 1;
        bags[i].dest_city = rand() % 26 + 'A';
        num_bags++;
    }
}

void print_bag(Bag bag) {
    printf("Flight %d, Carousel %d, Dest: %c\n", bag.flight_num, bag.carousel_num, bag.dest_city);
}

void sort_bags(int (*cmp)(const void *, const void *)) {
    qsort(bags, num_bags, sizeof(Bag), cmp);
}

int cmp_flight_num(const void *a, const void *b) {
    return ((Bag *)a)->flight_num - ((Bag *)b)->flight_num;
}

int cmp_carousel_num(const void *a, const void *b) {
    return ((Bag *)a)->carousel_num - ((Bag *)b)->carousel_num;
}

int cmp_dest_city(const void *a, const void *b) {
    return ((Bag *)a)->dest_city - ((Bag *)b)->dest_city;
}

void print_sorted_bags(int (*cmp)(const void *, const void *)) {
    sort_bags(cmp);
    printf("Sorted by %s:\n", cmp == cmp_flight_num? "flight number" :
            cmp == cmp_carousel_num? "carousel number" : "destination city");
    for (int i = 0; i < num_bags; i++) {
        print_bag(bags[i]);
    }
}

int main() {
    srand(time(NULL));
    init_bags();
    print_sorted_bags(cmp_flight_num);
    print_sorted_bags(cmp_carousel_num);
    print_sorted_bags(cmp_dest_city);
    return 0;
}