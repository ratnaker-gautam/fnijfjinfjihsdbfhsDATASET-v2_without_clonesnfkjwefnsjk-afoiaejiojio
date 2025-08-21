//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BAGGAGE 100
#define MAX_PASSENGERS 100

typedef struct {
    int id;
    char name[20];
    char destination[20];
    char* baggage[MAX_BAGGAGE];
    int baggage_count;
} Passenger;

typedef struct {
    int id;
    char name[20];
    char type[20];
    int weight;
} Baggage;

void init_passenger(Passenger* passenger) {
    passenger->id = 0;
    strcpy(passenger->name, "");
    strcpy(passenger->destination, "");
    passenger->baggage_count = 0;
}

void init_baggage(Baggage* baggage) {
    baggage->id = 0;
    strcpy(baggage->name, "");
    strcpy(baggage->type, "");
    baggage->weight = 0;
}

int add_passenger(Passenger* passengers, int* passenger_count, const char* name, const char* destination) {
    if (*passenger_count >= MAX_PASSENGERS) {
        return 0;
    }

    int id = (*passenger_count)++;
    Passenger* passenger = &passengers[id];
    strcpy(passenger->name, name);
    strcpy(passenger->destination, destination);

    return id;
}

int add_baggage(Baggage* baggage, int* baggage_count, const char* name, const char* type, int weight) {
    if (*baggage_count >= MAX_BAGGAGE) {
        return 0;
    }

    int id = (*baggage_count)++;
    Baggage* b = &baggage[id];
    strcpy(b->name, name);
    strcpy(b->type, type);
    b->weight = weight;

    return id;
}

void check_in(Passenger* passengers, int passenger_count, Baggage* baggage, int baggage_count) {
    for (int i = 0; i < passenger_count; i++) {
        Passenger* passenger = &passengers[i];
        for (int j = 0; j < passenger->baggage_count; j++) {
            Baggage* b = &baggage[j];
            if (strcmp(passenger->baggage[j], b->name) == 0) {
                printf("Passenger %s checked in baggage %s\n", passenger->name, b->name);
                break;
            }
        }
    }
}

void sort_baggage(Baggage* baggage, int baggage_count) {
    for (int i = 0; i < baggage_count; i++) {
        for (int j = i + 1; j < baggage_count; j++) {
            if (baggage[i].weight < baggage[j].weight) {
                Baggage temp = baggage[i];
                baggage[i] = baggage[j];
                baggage[j] = temp;
            }
        }
    }
}

int main() {
    Passenger passengers[MAX_PASSENGERS];
    int passenger_count = 0;
    Baggage baggage[MAX_BAGGAGE];
    int baggage_count = 0;

    add_passenger(passengers, &passenger_count, "John", "New York");
    add_passenger(passengers, &passenger_count, "Jane", "Paris");
    add_passenger(passengers, &passenger_count, "Bob", "Tokyo");
    add_passenger(passengers, &passenger_count, "Alice", "Moscow");

    add_baggage(baggage, &baggage_count, "bag1", "small", 10);
    add_baggage(baggage, &baggage_count, "bag2", "medium", 20);
    add_baggage(baggage, &baggage_count, "bag3", "large", 30);
    add_baggage(baggage, &baggage_count, "bag4", "extra large", 40);

    check_in(passengers, passenger_count, baggage, baggage_count);

    sort_baggage(baggage, baggage_count);

    for (int i = 0; i < baggage_count; i++) {
        printf("Baggage %s of weight %d\n", baggage[i].name, baggage[i].weight);
    }

    return 0;
}