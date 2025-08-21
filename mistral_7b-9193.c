//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define KNIGHT_SIZE 24

typedef struct {
    char name[32];
    int health;
    int strength;
} Knight;

Knight* create_knight(const char* name) {
    Knight* new_knight = (Knight*) malloc(sizeof(Knight));
    if (new_knight == NULL) {
        printf("Lord, the memory is full! Thou canst not create a new knight!\n");
        return NULL;
    }

    strcpy(new_knight->name, name);
    new_knight->health = 100;
    new_knight->strength = 20;

    return new_knight;
}

void display_knight(const Knight* knight) {
    printf("Sir %s, thy health is %d and thy strength is %d.\n", knight->name, knight->health, knight->strength);
}

void free_knight(Knight* knight) {
    free(knight);
    printf("Sir %s hath been laid to rest.\n", knight->name);
}

int main() {
    Knight* SirGalahad = create_knight("Sir Galahad");
    if (SirGalahad != NULL) {
        display_knight(SirGalahad);
        free_knight(SirGalahad);
    }

    Knight* SirLancelot = create_knight("Sir Lancelot");
    if (SirLancelot != NULL) {
        display_knight(SirLancelot);
        free_knight(SirLancelot);
    }

    Knight* SirPercival = create_knight("Sir Percival");
    if (SirPercival != NULL) {
        display_knight(SirPercival);
        free_knight(SirPercival);
    }

    return 0;
}