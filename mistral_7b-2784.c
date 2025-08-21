//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#define MAX_BARREL_VOLUME 500 // Maximum volume of rainwater barrel in liters
#define MAX_FILTER_VOLUME 10 // Maximum volume of clay filter in liters
#define WATER_DENSITY 1000 // Density of water in kg/m3
#define CLAY_FILTER_EFFICIENCY 0.9 // Efficiency of clay filter in removing impurities

typedef struct {
    float volume; // Current volume of water in barrel in liters
} barrel_t;

typedef struct {
    float volume; // Current volume of water in filter in liters
} filter_t;

void print_status(barrel_t barrel, filter_t filter) {
    printf("Barrel:\n");
    printf("Volume: %.2f liters\n", barrel.volume);

    printf("Filter:\n");
    printf("Volume: %.2f liters\n", filter.volume);
}

void fill_barrel(barrel_t *barrel) {
    float rain_volume;

    printf("Rain is falling...\n");
    rain_volume = (MAX_BARREL_VOLUME / 1000) * 10; // Convert liters to cubic meters for rain calculation

    if (barrel->volume + rain_volume <= MAX_BARREL_VOLUME) {
        barrel->volume += rain_volume;
        printf("Rainwater collected: %.2f liters\n", rain_volume * 10);
    } else {
        printf("Barrel is full! Rainwater cannot be collected.\n");
    }
}

void filter_water(barrel_t *barrel, filter_t *filter) {
    float filtered_water_volume;

    if (barrel->volume > 0) {
        filtered_water_volume = barrel->volume * CLAY_FILTER_EFFICIENCY;
        barrel->volume -= filtered_water_volume;
        filter->volume += filtered_water_volume;

        printf("Filtered water collected: %.2f liters\n", filtered_water_volume * 10);
    } else {
        printf("No water in the barrel to filter.\n");
    }
}

int main() {
    barrel_t barrel;
    filter_t filter;

    barrel.volume = 0;
    filter.volume = 0;

    while (1) {
        fill_barrel(&barrel);
        print_status(barrel, filter);

        if (barrel.volume > 0) {
            filter_water(&barrel, &filter);
            print_status(barrel, filter);
        }
    }

    return 0;
}