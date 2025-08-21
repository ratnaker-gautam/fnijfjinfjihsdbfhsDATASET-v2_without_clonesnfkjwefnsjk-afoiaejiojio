//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: cheerful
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
    int gold;
    creature *creatures[10];
    int num_creatures;
} room;

typedef struct {
    char *name;
    char *description;
    room *rooms[10];
    int num_rooms;
} world;

world *create_world() {
    world *w = malloc(sizeof(world));
    w->name = "Happy World";
    w->description = "A world of joy and laughter.";
    w->num_rooms = 0;
    return w;
}

room *create_room(world *w, char *name, char *description) {
    room *r = malloc(sizeof(room));
    r->name = name;
    r->description = description;
    r->gold = 0;
    r->num_creatures = 0;
    w->rooms[w->num_rooms++] = r;
    return r;
}

creature *create_creature(room *r, char *name, char *description, int health, int attack, int defense) {
    creature *c = malloc(sizeof(creature));
    c->name = name;
    c->description = description;
    c->health = health;
    c->attack = attack;
    c->defense = defense;
    r->creatures[r->num_creatures++] = c;
    return c;
}

void print_world(world *w) {
    printf("Welcome to %s!\n", w->name);
    printf("%s\n", w->description);
    for (int i = 0; i < w->num_rooms; i++) {
        printf("Room %d: %s\n", i + 1, w->rooms[i]->name);
        printf("%s\n", w->rooms[i]->description);
        for (int j = 0; j < w->rooms[i]->num_creatures; j++) {
            printf("Creature %d: %s\n", j + 1, w->rooms[i]->creatures[j]->name);
            printf("%s\n", w->rooms[i]->creatures[j]->description);
        }
    }
}

int main() {
    world *w = create_world();
    room *r1 = create_room(w, "Room 1", "A room of pure delight.");
    create_creature(r1, "Fluffy", "A fluffy bunny.", 10, 1, 1);
    create_creature(r1, "Sparkles", "A sparkling unicorn.", 15, 2, 2);
    room *r2 = create_room(w, "Room 2", "A room of endless laughter.");
    create_creature(r2, "Giggles", "A giggling gnome.", 12, 3, 3);
    create_creature(r2, "Chuckles", "A chuckling fairy.", 14, 4, 4);
    print_world(w);
    return 0;
}