//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    NO_INVASION,
    INVASION_IMMINENT,
    INVASION_UNDERWAY
};

struct alien_invasion_data {
    int invasion_status;
    int num_ufos;
    int num_cities_destroyed;
};

void initialize_invasion_data(struct alien_invasion_data* data) {
    data->invasion_status = NO_INVASION;
    data->num_ufos = 0;
    data->num_cities_destroyed = 0;
}

void simulate_invasion(struct alien_invasion_data* data, float probability_of_invasion) {
    if (probability_of_invasion > rand() / (RAND_MAX + 1.0)) {
        data->invasion_status = INVASION_IMMINENT;
    }
}

void simulate_ufo_attacks(struct alien_invasion_data* data, float probability_of_destruction) {
    for (int i = 0; i < data->num_ufos; i++) {
        if (probability_of_destruction > rand() / (RAND_MAX + 1.0)) {
            data->num_cities_destroyed++;
        }
    }
}

void print_invasion_status(struct alien_invasion_data* data) {
    switch (data->invasion_status) {
        case NO_INVASION:
            printf("There is no alien invasion.\n");
            break;
        case INVASION_IMMINENT:
            printf("An alien invasion is imminent.\n");
            break;
        case INVASION_UNDERWAY:
            printf("An alien invasion is underway.\n");
            printf("Number of UFOs: %d\n", data->num_ufos);
            printf("Number of cities destroyed: %d\n", data->num_cities_destroyed);
            break;
    }
}

int main() {
    srand(time(NULL));

    struct alien_invasion_data invasion_data;
    initialize_invasion_data(&invasion_data);

    float probability_of_invasion = 0.1;
    float probability_of_destruction = 0.5;

    simulate_invasion(&invasion_data, probability_of_invasion);

    if (invasion_data.invasion_status == INVASION_IMMINENT) {
        invasion_data.num_ufos = 10;
        simulate_ufo_attacks(&invasion_data, probability_of_destruction);
    }

    print_invasion_status(&invasion_data);

    return 0;
}