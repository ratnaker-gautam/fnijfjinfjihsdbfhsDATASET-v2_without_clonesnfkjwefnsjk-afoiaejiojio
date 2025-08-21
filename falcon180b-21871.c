//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_POINTS 10
#define MAX_STREET_LENGTH 100
#define MAX_CITY_LENGTH 50
#define MAX_STATE_LENGTH 50
#define MAX_ZIP_LENGTH 10

typedef struct {
    char street[MAX_STREET_LENGTH + 1];
    char city[MAX_CITY_LENGTH + 1];
    char state[MAX_STATE_LENGTH + 1];
    char zip[MAX_ZIP_LENGTH + 1];
    float latitude;
    float longitude;
} Address;

Address addresses[NUM_POINTS];

void generate_random_addresses() {
    srand(time(NULL));
    for (int i = 0; i < NUM_POINTS; i++) {
        Address *address = &addresses[i];
        address->street[0] = '\0';
        address->city[0] = '\0';
        address->state[0] = '\0';
        address->zip[0] = '\0';
        address->latitude = rand() % 10000 / 100.0 - 50.0;
        address->longitude = rand() % 10000 / 100.0 - 50.0;
    }
}

void print_addresses() {
    for (int i = 0; i < NUM_POINTS; i++) {
        Address *address = &addresses[i];
        printf("Address %d:\n", i + 1);
        printf("Street: %s\n", address->street);
        printf("City: %s\n", address->city);
        printf("State: %s\n", address->state);
        printf("Zip: %s\n", address->zip);
        printf("Latitude: %f\n", address->latitude);
        printf("Longitude: %f\n\n", address->longitude);
    }
}

int main() {
    generate_random_addresses();
    print_addresses();
    return 0;
}