//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_ALIENS 20
#define MAX_ITEMS 30

typedef struct {
    char name[20];
    int health;
    int attack;
    int defense;
} alien;

typedef struct {
    char name[20];
    int value;
} item;

typedef struct {
    char name[20];
    alien aliens[MAX_ALIENS];
    item items[MAX_ITEMS];
} planet;

void generate_planet(planet* p) {
    for(int i=0; i<MAX_ALIENS; i++) {
        p->aliens[i].health = rand() % 100 + 1;
        p->aliens[i].attack = rand() % 100 + 1;
        p->aliens[i].defense = rand() % 100 + 1;
        sprintf(p->aliens[i].name, "Alien %d", i+1);
    }

    for(int i=0; i<MAX_ITEMS; i++) {
        p->items[i].value = rand() % 100 + 1;
        sprintf(p->items[i].name, "Item %d", i+1);
    }
}

void print_planet(planet* p) {
    printf("Planet: %s\n", p->name);
    for(int i=0; i<MAX_ALIENS; i++) {
        printf("Alien: %s\n", p->aliens[i].name);
        printf("Health: %d\n", p->aliens[i].health);
        printf("Attack: %d\n", p->aliens[i].attack);
        printf("Defense: %d\n", p->aliens[i].defense);
        printf("\n");
    }

    for(int i=0; i<MAX_ITEMS; i++) {
        printf("Item: %s\n", p->items[i].name);
        printf("Value: %d\n", p->items[i].value);
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    planet planets[MAX_PLANETS];

    for(int i=0; i<MAX_PLANETS; i++) {
        generate_planet(&planets[i]);
    }

    printf("Choose your destination:\n");
    for(int i=0; i<MAX_PLANETS; i++) {
        printf("%d. %s\n", i+1, planets[i].name);
    }

    int choice;
    scanf("%d", &choice);

    printf("You have chosen %s.\n", planets[choice-1].name);
    print_planet(&planets[choice-1]);

    return 0;
}