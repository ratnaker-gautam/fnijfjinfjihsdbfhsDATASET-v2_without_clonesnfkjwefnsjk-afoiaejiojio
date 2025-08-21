//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SURVIVORS 10
#define RESOURCE_LIMIT 100
#define SCAVENGE_CHANCE 75

typedef struct {
    char name[20];
    int resources;
    int health;
} Survivor;

typedef struct {
    int food;
    int water;
} Supplies;

void initialize_survivors(Survivor survivors[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(survivors[i].name, sizeof(survivors[i].name), "Survivor%d", i + 1);
        survivors[i].resources = rand() % RESOURCE_LIMIT;
        survivors[i].health = (rand() % 100) + 1; // Health between 1 and 100
    }
}

int scavenge(Survivor *survivor, Supplies *supplies) {
    int find_resources = rand() % 100;
    if (find_resources < SCAVENGE_CHANCE) {
        int found_food = rand() % 20;
        int found_water = rand() % 20;
        supplies->food += found_food;
        supplies->water += found_water;
        survivor->resources += found_food + found_water;
        printf("%s successfully scavenged resources: Food: %d, Water: %d\n", survivor->name, found_food, found_water);
        return 1;
    }
    printf("%s failed to scavenge...\n", survivor->name);
    return 0;
}

void display_status(Survivor survivors[], int count, Supplies supplies) {
    printf("\nCurrent Supplies:\n");
    printf("Food: %d, Water: %d\n", supplies.food, supplies.water);
    
    printf("\nSurvivors Status:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - Resources: %d, Health: %d\n", survivors[i].name, survivors[i].resources, survivors[i].health);
    }
}

void handle_health(Survivor *survivor) {
    if (survivor->health <= 0) {
        printf("%s has perished.\n", survivor->name);
        survivor->resources = 0; // No resources if dead
    } else {
        printf("%s is alive with health: %d\n", survivor->name, survivor->health);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Survivor survivors[MAX_SURVIVORS];
    Supplies supplies = {0, 0};
    
    initialize_survivors(survivors, MAX_SURVIVORS);
    
    display_status(survivors, MAX_SURVIVORS, supplies);
    
    for (int day = 1; day <= 7; day++) {
        printf("\n--- Day %d: ---\n", day);
        
        for (int i = 0; i < MAX_SURVIVORS; i++) {
            if (rand() % 100 < 50) { // 50% chance to scavenge
                scavenge(&survivors[i], &supplies);
            }
            survivors[i].health -= rand() % 20; // Random health loss
            
            handle_health(&survivors[i]);
        }
        
        display_status(survivors, MAX_SURVIVORS, supplies);
        
        // Check for game over (all dead)
        int all_dead = 1;
        for (int i = 0; i < MAX_SURVIVORS; i++) {
            if (survivors[i].health > 0) {
                all_dead = 0;
                break;
            }
        }
        if (all_dead) {
            printf("All survivors have perished! The end is here...\n");
            return 0; // Exit if all are dead
        }
    }
    
    printf("Survivors have endured for one week. The wasteland remains unforgiving.\n");
    return 0;
}