//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_BAGGAGE 100
#define MAX_BELTS 3
#define MIN_ARRIVAL_TIME 10
#define MAX_ARRIVAL_TIME 200
#define MIN_PROCESS_TIME 1
#define MAX_PROCESS_TIME 5

typedef struct {
    int id;
    int arrival_time;
    int processing_time;
} Baggage;

void print_baggage(Baggage b) {
    printf("Baggage %d: Arrival time = %d, Processing time = %d\n", b.id, b.arrival_time, b.processing_time);
}

void simulate_belt(int belt_number, Baggage* baggage_queue, int* current_time) {
    while (baggage_queue[0].arrival_time <= *current_time) {
        Baggage temp = baggage_queue[0];
        printf("Belt %d: Processing baggage %d\n", belt_number, temp.id);
        print_baggage(temp);

        baggage_queue[0] = baggage_queue[++*current_time];
    }
}

int main() {
    srand(time(NULL));

    Baggage baggage[MAX_BAGGAGE];
    int current_time = 0;

    for (int i = 0; i < MAX_BAGGAGE; ++i) {
        baggage[i].id = i + 1;
        baggage[i].arrival_time = rand() % (MAX_ARRIVAL_TIME - MIN_ARRIVAL_TIME + 1) + MIN_ARRIVAL_TIME;
        baggage[i].processing_time = rand() % (MAX_PROCESS_TIME - MIN_PROCESS_TIME + 1) + MIN_PROCESS_TIME;
    }

    for (int belt_number = 0; belt_number < MAX_BELTS; ++belt_number) {
        printf("Belt %d:\n", belt_number);

        for (int time = 0; time <= current_time; ++time) {
            simulate_belt(belt_number, baggage, &current_time);
        }

        printf("\n");
    }

    return 0;
}