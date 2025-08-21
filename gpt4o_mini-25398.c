//GPT-4o-mini DATASET v1.0 Category: Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int energy;
    float floating;
} Entity;

void init_entity(Entity *e, const char *name) {
    strncpy(e->name, name, MAX_NAME_LENGTH);
    e->energy = rand() % 100;
    e->floating = (float)(rand() % 100) / 10.0;
}

void display_entity(Entity *e) {
    printf("Entity: %s\n", e->name);
    printf("   Energy: %d\n", e->energy);
    printf("   Floating: %.1f\n", e->floating);
}

void surreal_interaction(Entity *e1, Entity *e2) {
    printf("\nIn a world where logic dissolves:\n");
    printf("%s whispers secrets to the clouds while %s dances with shadows.\n", e1->name, e2->name);
    
    if (e1->energy > e2->energy) {
        printf("%s bathes in the shimmering moonlight, siphoning strength from the stars.\n", e1->name);
        e1->energy += 10;
        e2->energy -= 5;
    } else {
        printf("%s rides a wave of stardust, enveloping %s in dreams of forgotten realms.\n", e2->name, e1->name);
        e2->energy += 10;
        e1->energy -= 5;
    }
}

void dream_of_entities(Entity *entities, int count) {
    printf("\nIn the garden of fragmented dreams:\n");

    for (int i = 0; i < count; i++) {
        printf("%s never wakes, yet floats through a world of intertwined fantasies.\n", entities[i].name);
    }

    printf("\nAs if summoned by an unseen force, the entities begin to glow...\n");
}

void transform_entities(Entity *entities, int count) {
    for (int i = 0; i < count; i++) {
        float change = ((rand() % 20) - 10) / 10.0;
        entities[i].floating += change;

        if (entities[i].floating < 0) {
            entities[i].floating = 0;
        }

        printf("%s now floats at height %.1f, as the ground whispers tales of their existence.\n",
               entities[i].name, entities[i].floating);
    }
}

int main() {
    srand(time(NULL));

    Entity entities[MAX_SIZE];
    int count = 5;

    init_entity(&entities[0], "The Lost Mirror");
    init_entity(&entities[1], "Whispering Echo");
    init_entity(&entities[2], "Dancing Flame");
    init_entity(&entities[3], "Fading Star");
    init_entity(&entities[4], "Wandering Shadow");

    printf("Welcome to the Surreal Universe of Entities!\n\n");
    
    for (int i = 0; i < count; i++) {
        display_entity(&entities[i]);
    }

    surreal_interaction(&entities[0], &entities[1]);
    surreal_interaction(&entities[2], &entities[3]);
    dream_of_entities(entities, count);
    transform_entities(entities, count);

    printf("\nAs the cycle of surrealism continues, the entities intertwine their fates...\n");
    return 0;
}