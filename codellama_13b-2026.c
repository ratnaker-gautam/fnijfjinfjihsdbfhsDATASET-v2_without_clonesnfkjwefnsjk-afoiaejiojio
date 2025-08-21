//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BAGGAGE 100
#define MAX_PASSENGERS 100

typedef struct {
    char id[10];
    char name[50];
    char destination[50];
    int num_baggage;
    struct baggage_t {
        char id[10];
        char description[50];
        int weight;
        int price;
    } baggage[MAX_BAGGAGE];
} passenger_t;

void initialize_passenger(passenger_t* passenger) {
    memset(passenger, 0, sizeof(passenger_t));
    passenger->num_baggage = 0;
}

void add_baggage(passenger_t* passenger, char* id, char* description, int weight, int price) {
    if (passenger->num_baggage >= MAX_BAGGAGE) {
        fprintf(stderr, "Error: too many baggage items\n");
        exit(1);
    }
    strcpy(passenger->baggage[passenger->num_baggage].id, id);
    strcpy(passenger->baggage[passenger->num_baggage].description, description);
    passenger->baggage[passenger->num_baggage].weight = weight;
    passenger->baggage[passenger->num_baggage].price = price;
    passenger->num_baggage++;
}

void print_passenger(passenger_t* passenger) {
    printf("Passenger %s (%s):\n", passenger->name, passenger->id);
    printf("Destination: %s\n", passenger->destination);
    printf("Baggage (%d):\n", passenger->num_baggage);
    for (int i = 0; i < passenger->num_baggage; i++) {
        printf("%s (%s): weight = %d, price = %d\n", passenger->baggage[i].id, passenger->baggage[i].description, passenger->baggage[i].weight, passenger->baggage[i].price);
    }
}

int main() {
    passenger_t passengers[MAX_PASSENGERS];
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        initialize_passenger(&passengers[i]);
    }

    add_baggage(&passengers[0], "123456789", "Book", 500, 100);
    add_baggage(&passengers[0], "987654321", "Sweater", 200, 50);
    add_baggage(&passengers[1], "111111111", "Suitcase", 5000, 1000);
    add_baggage(&passengers[1], "222222222", "Backpack", 1000, 500);
    add_baggage(&passengers[2], "333333333", "Bicycle", 100, 10);
    add_baggage(&passengers[2], "444444444", "Guitar", 500, 200);

    print_passenger(&passengers[0]);
    print_passenger(&passengers[1]);
    print_passenger(&passengers[2]);

    return 0;
}