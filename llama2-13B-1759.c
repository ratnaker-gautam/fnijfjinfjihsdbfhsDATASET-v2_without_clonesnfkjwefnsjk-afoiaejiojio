//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANTS 10
#define MAX_SEASONS 4

// Define plant types and their details
typedef struct plant {
    char name[20];
    int growth_time;
    int harvest_time;
    int water_needed;
} plant;

typedef struct garden {
    plant plants[MAX_PLANTS];
    int current_season;
} garden;

// Function prototypes
void plant_seed(garden *g, char *name, int growth_time, int water_needed);
void water_plant(garden *g, int index);
void harvest_plant(garden *g, int index);
void change_season(garden *g);

int main() {
    srand(time(NULL));

    // Create a new garden
    garden g;
    for (int i = 0; i < MAX_PLANTS; i++) {
        g.plants[i].name[0] = '\0';
        g.plants[i].growth_time = 0;
        g.plants[i].harvest_time = 0;
        g.plants[i].water_needed = 0;
    }
    g.current_season = 0;

    // Plant some seeds
    plant_seed(&g, "sunflower", 30, 5);
    plant_seed(&g, "tomato", 70, 10);
    plant_seed(&g, "basil", 20, 5);

    // Water and harvest plants
    while (1) {
        printf("Current season: %d\n", g.current_season);

        // Water plants
        for (int i = 0; i < MAX_PLANTS; i++) {
            if (g.plants[i].water_needed > 0) {
                water_plant(&g, i);
            }
        }

        // Check for harvestable plants
        for (int i = 0; i < MAX_PLANTS; i++) {
            if (g.plants[i].harvest_time > 0) {
                harvest_plant(&g, i);
            }
        }

        // Change season
        change_season(&g);

        // Check for quit
        if (getchar() == 'q') {
            break;
        }
    }

    return 0;
}

// Plant a seed
void plant_seed(garden *g, char *name, int growth_time, int water_needed) {
    // Check if there is enough space in the garden
    if (g->current_season < MAX_SEASONS && g->plants[0].name[0] == '\0') {
        strcpy(g->plants[0].name, name);
        g->plants[0].growth_time = growth_time;
        g->plants[0].harvest_time = growth_time + 10; // 10 days for growth
        g->plants[0].water_needed = water_needed;
        g->current_season++;
    }
}

// Water a plant
void water_plant(garden *g, int index) {
    g->plants[index].water_needed -= 5; // 5 water units per day
    if (g->plants[index].water_needed <= 0) {
        g->plants[index].water_needed = 0;
    }
}

// Harvest a plant
void harvest_plant(garden *g, int index) {
    g->plants[index].harvest_time -= 10; // 10 days for harvest
    if (g->plants[index].harvest_time <= 0) {
        g->plants[index].harvest_time = 0;
        printf("Harvested %s\n", g->plants[index].name);
    }
}

// Change the current season
void change_season(garden *g) {
    g->current_season++;
    if (g->current_season >= MAX_SEASONS) {
        g->current_season = 0;
    }
}