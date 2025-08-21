//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGGAGE 10
#define MAX_PASSENGERS 100

typedef struct {
    char name[32];
    int age;
    int checked_baggage;
    int carry_on_baggage;
} passenger_t;

typedef struct {
    int id;
    int weight;
    char type[16];
    int owner_id;
} baggage_t;

void print_passenger_info(passenger_t* passenger) {
    printf("Name: %s\n", passenger->name);
    printf("Age: %d\n", passenger->age);
    printf("Checked baggage: %d\n", passenger->checked_baggage);
    printf("Carry-on baggage: %d\n", passenger->carry_on_baggage);
}

void print_baggage_info(baggage_t* baggage) {
    printf("ID: %d\n", baggage->id);
    printf("Weight: %d\n", baggage->weight);
    printf("Type: %s\n", baggage->type);
    printf("Owner ID: %d\n", baggage->owner_id);
}

int main() {
    passenger_t passengers[MAX_PASSENGERS];
    baggage_t baggage[MAX_BAGGAGE];

    // initialize passengers
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        strcpy(passengers[i].name, "Passenger #");
        passengers[i].age = i * 10;
        passengers[i].checked_baggage = i * 10;
        passengers[i].carry_on_baggage = i * 10;
    }

    // initialize baggage
    for (int i = 0; i < MAX_BAGGAGE; i++) {
        baggage[i].id = i;
        baggage[i].weight = i * 10;
        strcpy(baggage[i].type, "BAG");
        baggage[i].owner_id = i * 10;
    }

    // print passenger and baggage information
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        print_passenger_info(&passengers[i]);
    }
    for (int i = 0; i < MAX_BAGGAGE; i++) {
        print_baggage_info(&baggage[i]);
    }

    // simulate baggage handling
    for (int i = 0; i < MAX_BAGGAGE; i++) {
        int passenger_id = baggage[i].owner_id;
        passengers[passenger_id].checked_baggage--;
        passengers[passenger_id].carry_on_baggage--;
    }

    // print passenger and baggage information again
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        print_passenger_info(&passengers[i]);
    }
    for (int i = 0; i < MAX_BAGGAGE; i++) {
        print_baggage_info(&baggage[i]);
    }

    return 0;
}