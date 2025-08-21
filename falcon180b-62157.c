//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_TRUCKS 10
#define MAX_FLIGHTS 20

typedef struct {
    int flight_num;
    int destination;
    int num_bags;
} Flight;

typedef struct {
    int truck_num;
    int num_bags;
} Truck;

Flight flights[MAX_FLIGHTS];
Truck trucks[MAX_TRUCKS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_num = i + 1;
        flights[i].destination = rand() % 100 + 1;
        flights[i].num_bags = rand() % 50 + 1;
    }
}

void generate_trucks() {
    int i;
    for (i = 0; i < MAX_TRUCKS; i++) {
        trucks[i].truck_num = i + 1;
        trucks[i].num_bags = 0;
    }
}

void assign_bags_to_trucks(int num_trucks) {
    int i, j, bags_left = 0;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        for (j = 0; j < num_trucks; j++) {
            if (trucks[j].num_bags == 0 && bags_left > 0) {
                trucks[j].num_bags++;
                bags_left--;
            }
        }
    }
}

void print_truck_assignments() {
    int i, j;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d -> ", flights[i].flight_num);
        for (j = 0; j < MAX_TRUCKS; j++) {
            if (trucks[j].num_bags == flights[i].num_bags) {
                printf("%d ", trucks[j].truck_num);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_flights();
    generate_trucks();
    int num_trucks = rand() % MAX_TRUCKS + 1;
    assign_bags_to_trucks(num_trucks);
    printf("Baggage assignments:\n");
    print_truck_assignments();
    return 0;
}