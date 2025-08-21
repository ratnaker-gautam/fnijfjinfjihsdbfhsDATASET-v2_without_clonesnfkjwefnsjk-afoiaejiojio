//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100
#define MAX_THEORY_LENGTH 50
#define MAX_ENTITIES 50
#define MAX_ENTITY_LENGTH 20

typedef struct {
    char name[MAX_ENTITY_LENGTH];
    int involved;
} Entity;

typedef struct {
    char theory[MAX_THEORY_LENGTH];
    int num_entities;
    Entity entities[MAX_ENTITIES];
} Theory;

void generate_entity(Entity* entity) {
    strcpy(entity->name, "Entity ");
    int i = strlen(entity->name);
    while (i < MAX_ENTITY_LENGTH) {
        entity->name[i] = rand() % 26 + 'a';
        i++;
    }
    entity->involved = rand() % 2;
}

void generate_theory(Theory* theory) {
    strcpy(theory->theory, "Theory ");
    int i = strlen(theory->theory);
    while (i < MAX_THEORY_LENGTH) {
        theory->theory[i] = rand() % 26 + 'a';
        i++;
    }
    theory->num_entities = rand() % (MAX_ENTITIES - 1) + 2;
    for (int j = 0; j < theory->num_entities; j++) {
        generate_entity(&theory->entities[j]);
    }
}

void print_theory(Theory* theory) {
    printf("Theory: %s\n", theory->theory);
    printf("Entities Involved:\n");
    for (int i = 0; i < theory->num_entities; i++) {
        printf("- %s (%s)\n", theory->entities[i].name, theory->entities[i].involved? "Involved" : "Not Involved");
    }
}

int main() {
    srand(time(NULL));
    Theory theories[MAX_THEORIES];
    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_theory(&theories[i]);
        print_theory(&theories[i]);
    }
    return 0;
}