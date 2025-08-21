//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GARDEN_SIZE 1000000
#define NUM_SPECIES 26
#define MIN_WEIGHT 1
#define MAX_WEIGHT 100

typedef struct {
    char name[3];
    int weight;
} Plant;

typedef struct {
    Plant* plants;
    int size;
} Garden;

void create_garden(Garden* garden) {
    garden->plants = (Plant*)calloc(GARDEN_SIZE, sizeof(Plant));
    srand(time(NULL));
    for (int i = 0; i < GARDEN_SIZE; i++) {
        strncpy(garden->plants[i].name, "ABC", 3); // Set placeholder names
        garden->plants[i].weight = 1 + rand() % (MAX_WEIGHT - MIN_WEIGHT + 1);
    }
    garden->size = GARDEN_SIZE;
}

void find_heaviest_plants(Garden* garden, int num_plants, Plant* heaviest_plants) {
    int indices[num_plants];
    Plant temp;
    for (int i = 0; i < num_plants; i++) {
        indices[i] = i;
    }
    for (int i = 0; i < num_plants - 1; i++) {
        for (int j = i + 1; j < num_plants; j++) {
            if (garden->plants[indices[j]].weight > garden->plants[indices[i]].weight) {
                int swap = indices[i];
                indices[i] = indices[j];
                indices[j] = swap;
            }
        }
    }
    for (int i = 0; i < num_plants; i++) {
        heaviest_plants[i] = garden->plants[indices[i]];
    }
}

int main() {
    Garden my_garden;
    Plant heaviest_plants[NUM_SPECIES];
    int num_heaviest = NUM_SPECIES;

    create_garden(&my_garden);

    clock_t start = clock();
    find_heaviest_plants(&my_garden, NUM_SPECIES, heaviest_plants);
    clock_t end = clock();

    printf("Found %d heaviest plants:\n", num_heaviest);
    for (int i = 0; i < num_heaviest; i++) {
        printf("Species: %s, Weight: %d\n", heaviest_plants[i].name, heaviest_plants[i].weight);
    }

    printf("Time elapsed: %f seconds\n", (float)(end - start) / CLOCKS_PER_SEC);

    free(my_garden.plants);

    return 0;
}