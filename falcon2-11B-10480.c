//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int num_bags = 10;
    int num_flights = 5;
    int num_luggages_per_flight = 50;
    int num_bags_per_flight = 10;

    srand(time(NULL));

    int i, j, k;
    int flights[num_flights];
    int bags_per_flight[num_flights];
    int bags[num_bags];
    int flights_arrived[num_flights];
    int bags_per_flight_arrived[num_flights];

    for (i = 0; i < num_flights; i++) {
        flights[i] = rand() % (num_luggages_per_flight + 1);
        bags_per_flight[i] = rand() % (num_bags_per_flight + 1);
        printf("Flight %d: %d bags + %d luggages\n", i+1, bags_per_flight[i], flights[i]);
        flights_arrived[i] = 0;
        bags_per_flight_arrived[i] = 0;
    }

    printf("Simulation started...\n");
    for (i = 0; i < num_flights; i++) {
        if (flights_arrived[i] < flights[i]) {
            for (j = 0; j < bags_per_flight_arrived[i]; j++) {
                if (bags[j]!= -1) {
                    printf("Bag %d found in flight %d\n", bags[j], i+1);
                    bags[j] = -1;
                }
            }
            for (j = 0; j < bags_per_flight_arrived[i]; j++) {
                bags[j] = rand() % (num_bags_per_flight + 1);
                bags_per_flight_arrived[i]++;
                if (bags_per_flight_arrived[i] == bags_per_flight[i]) {
                    flights_arrived[i]++;
                }
            }
        } else {
            printf("Flight %d arrived\n", i+1);
            flights_arrived[i] = 0;
        }
    }

    printf("Simulation completed.\n");

    return 0;
}