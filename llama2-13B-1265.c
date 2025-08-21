//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_FOOD 10

typedef struct guest {
    char name[50];
    int arrival_time;
    int departure_time;
} guest;

typedef struct food {
    char name[50];
    int quantity;
} food;

guest guests[MAX_GUESTS];
food foods[MAX_FOOD];

void simulate_arrivals();
void serve_food();
void clean_up();

int main() {
    srand(time(NULL));

    // Initialize guests and food
    for (int i = 0; i < MAX_GUESTS; i++) {
        strcpy(guests[i].name, "Guest");
        guests[i].arrival_time = rand() % 10000 + 1;
        guests[i].departure_time = guests[i].arrival_time + rand() % 5000;
    }

    for (int i = 0; i < MAX_FOOD; i++) {
        strcpy(foods[i].name, "Food");
        foods[i].quantity = rand() % 10 + 1;
    }

    // Simulate arrivals
    simulate_arrivals();

    // Serve food
    serve_food();

    // Clean up
    clean_up();

    return 0;
}

void simulate_arrivals() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        // Simulate arrival time
        int arrival_time = guests[i].arrival_time;
        printf("Guest %d has arrived at %d\n", i + 1, arrival_time);

        // Update departure time
        guests[i].departure_time = arrival_time + rand() % 5000;
    }
}

void serve_food() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        // Serve food based on quantity
        for (int j = 0; j < foods[i].quantity; j++) {
            printf("Serving food %s to Guest %d\n", foods[i].name, i + 1);
        }
    }
}

void clean_up() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        // Update departure time
        guests[i].departure_time = guests[i].arrival_time + rand() % 5000;
    }
}