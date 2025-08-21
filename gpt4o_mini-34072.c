//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define SPACECRAFT_COUNT 3
#define MAX_ITEMS 5

typedef struct {
    int id;
    int fuel;
    int items[MAX_ITEMS];
    pthread_mutex_t lock;
} Spacecraft;

Spacecraft spacecrafts[SPACECRAFT_COUNT];

void* explore_space(void* arg) {
    Spacecraft* craft = (Spacecraft*)arg;

    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&craft->lock);
        if (craft->fuel <= 0) {
            printf("Spacecraft %d is out of fuel and can't explore!\n", craft->id);
            pthread_mutex_unlock(&craft->lock);
            break;
        }
        
        // Simulate space exploration
        printf("Spacecraft %d is exploring the galaxies...\n", craft->id);
        sleep(1);
        craft->fuel -= 10;  // Fuel consumption
        
        // Simulate finding an item
        if (rand() % 2) { // 50% chance to find an item
            for (int j = 0; j < MAX_ITEMS; j++) {
                if (craft->items[j] == 0) {
                    craft->items[j] = rand() % 100 + 1; // Random item ID
                    printf("Spacecraft %d found an item (%d)!\n", craft->id, craft->items[j]);
                    break;
                }
            }
        }
        
        pthread_mutex_unlock(&craft->lock);
        sleep(1);
    }
    return NULL;
}

void* refuel_spacecraft(void* arg) {
    Spacecraft* craft = (Spacecraft*)arg;

    while (1) {
        pthread_mutex_lock(&craft->lock);
        if (craft->fuel < 50) {
            printf("Refueling Spacecraft %d...\n", craft->id);
            craft->fuel += 50; // Refuel by 50 units
            if (craft->fuel > 100) {
                craft->fuel = 100; // Max fuel limit
            }
            printf("Spacecraft %d refueled to %d units!\n", craft->id, craft->fuel);
        }
        pthread_mutex_unlock(&craft->lock);
        sleep(5); // Check every 5 seconds
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t explorers[SPACECRAFT_COUNT];
    pthread_t refuelers[SPACECRAFT_COUNT];

    for (int i = 0; i < SPACECRAFT_COUNT; i++) {
        spacecrafts[i].id = i + 1;
        spacecrafts[i].fuel = 100;
        memset(spacecrafts[i].items, 0, sizeof(spacecrafts[i].items));
        pthread_mutex_init(&spacecrafts[i].lock, NULL);
        
        pthread_create(&explorers[i], NULL, explore_space, &spacecrafts[i]);
        pthread_create(&refuelers[i], NULL, refuel_spacecraft, &spacecrafts[i]);
    }

    for (int i = 0; i < SPACECRAFT_COUNT; i++) {
        pthread_join(explorers[i], NULL);
        pthread_cancel(refuelers[i]); // cancel refueling thread when exploration is done
    }

    for (int i = 0; i < SPACECRAFT_COUNT; i++) {
        pthread_mutex_destroy(&spacecrafts[i].lock);
    }

    printf("All spacecraft have finished their adventures!\n");
    return 0;
}