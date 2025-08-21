//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    char *description;
    int health;
    int attack;
    int defense;
} creature;

typedef struct {
    char *name;
    char *description;
    int capacity;
    creature **creatures;
} room;

typedef struct {
    char *name;
    char *description;
    room **rooms;
    int num_rooms;
} world;

world *create_world() {
    world *w = malloc(sizeof(world));
    w->name = "My World";
    w->description = "This is my world. There are many like it, but this one is mine.";
    w->num_rooms = 2;
    w->rooms = malloc(sizeof(room *) * w->num_rooms);

    room *r1 = malloc(sizeof(room));
    r1->name = "Room 1";
    r1->description = "This is the first room.";
    r1->capacity = 2;
    r1->creatures = malloc(sizeof(creature *) * r1->capacity);

    creature *c1 = malloc(sizeof(creature));
    c1->name = "Creature 1";
    c1->description = "This is the first creature.";
    c1->health = 100;
    c1->attack = 10;
    c1->defense = 5;

    r1->creatures[0] = c1;

    room *r2 = malloc(sizeof(room));
    r2->name = "Room 2";
    r2->description = "This is the second room.";
    r2->capacity = 1;
    r2->creatures = malloc(sizeof(creature *) * r2->capacity);

    creature *c2 = malloc(sizeof(creature));
    c2->name = "Creature 2";
    c2->description = "This is the second creature.";
    c2->health = 50;
    c2->attack = 5;
    c2->defense = 3;

    r2->creatures[0] = c2;

    w->rooms[0] = r1;
    w->rooms[1] = r2;

    return w;
}

void print_world(world *w) {
    printf("World: %s\n", w->name);
    printf("Description: %s\n", w->description);
    printf("Number of rooms: %d\n", w->num_rooms);

    for (int i = 0; i < w->num_rooms; i++) {
        printf("Room %d:\n", i + 1);
        printf("Name: %s\n", w->rooms[i]->name);
        printf("Description: %s\n", w->rooms[i]->description);
        printf("Capacity: %d\n", w->rooms[i]->capacity);

        for (int j = 0; j < w->rooms[i]->capacity; j++) {
            printf("Creature %d:\n", j + 1);
            printf("Name: %s\n", w->rooms[i]->creatures[j]->name);
            printf("Description: %s\n", w->rooms[i]->creatures[j]->description);
            printf("Health: %d\n", w->rooms[i]->creatures[j]->health);
            printf("Attack: %d\n", w->rooms[i]->creatures[j]->attack);
            printf("Defense: %d\n", w->rooms[i]->creatures[j]->defense);
        }
    }
}

void free_world(world *w) {
    for (int i = 0; i < w->num_rooms; i++) {
        free(w->rooms[i]->name);
        free(w->rooms[i]->description);
        for (int j = 0; j < w->rooms[i]->capacity; j++) {
            free(w->rooms[i]->creatures[j]->name);
            free(w->rooms[i]->creatures[j]->description);
            free(w->rooms[i]->creatures[j]);
        }
        free(w->rooms[i]->creatures);
        free(w->rooms[i]);
    }
    free(w->rooms);
    free(w->name);
    free(w->description);
    free(w);
}

int main() {
    world *w = create_world();
    print_world(w);
    free_world(w);
    return 0;
}