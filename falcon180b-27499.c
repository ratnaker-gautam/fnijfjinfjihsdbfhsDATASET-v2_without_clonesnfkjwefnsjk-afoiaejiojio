//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define NUM_CAROUSELS 4
#define BAG_SIZE 50

typedef struct {
    int flight_number;
    int carousel_number;
} FlightInfo;

typedef struct {
    int carousel_number;
    int num_bags;
} CarouselInfo;

void generate_flights(FlightInfo flights[]) {
    int i;
    srand(time(NULL));

    for (i = 0; i < NUM_FLIGHTS; i++) {
        flights[i].flight_number = rand() % NUM_FLIGHTS + 1;
        flights[i].carousel_number = rand() % NUM_CAROUSELS + 1;
    }
}

void generate_bags(int bags[], int num_bags) {
    int i;

    for (i = 0; i < num_bags; i++) {
        bags[i] = rand() % NUM_FLIGHTS + 1;
    }
}

void print_carousel_info(CarouselInfo carousels[]) {
    int i;

    for (i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d has %d bags\n", i + 1, carousels[i].num_bags);
    }
}

int main() {
    FlightInfo flights[NUM_FLIGHTS];
    CarouselInfo carousels[NUM_CAROUSELS];
    int bags[NUM_BAGS];

    generate_flights(flights);
    generate_bags(bags, NUM_BAGS);

    int i, j;
    for (i = 0; i < NUM_FLIGHTS; i++) {
        for (j = 0; j < NUM_BAGS; j++) {
            if (bags[j] == flights[i].flight_number) {
                carousels[flights[i].carousel_number - 1].num_bags++;
                break;
            }
        }
    }

    print_carousel_info(carousels);

    return 0;
}