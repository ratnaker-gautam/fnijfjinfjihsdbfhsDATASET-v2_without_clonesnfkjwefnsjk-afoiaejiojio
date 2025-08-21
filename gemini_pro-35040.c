//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    char *type;
    int value;
} attribute;

typedef struct {
    char *name;
    char *description;
    attribute *attributes;
    int num_attributes;
} entity;

int main() {
    // Create a database of entities
    entity entities[] = {
        {
            "Player",
            "The protagonist of the game.",
            (attribute[]) {
                {"name", "string", "John Doe"},
                {"strength", "int", 10},
                {"intelligence", "int", 12},
                {"agility", "int", 14}
            },
            4
        },
        {
            "Enemy",
            "An enemy that the player must defeat.",
            (attribute[]) {
                {"name", "string", "Grunt"},
                {"strength", "int", 8},
                {"intelligence", "int", 6},
                {"agility", "int", 10}
            },
            4
        },
        {
            "Item",
            "An item that the player can use or equip.",
            (attribute[]) {
                {"name", "string", "Health Potion"},
                {"type", "string", "Consumable"},
                {"effect", "string", "Heals 50 health points"}
            },
            3
        }
    };

    // Print the database to the console
    for (int i = 0; i < sizeof(entities) / sizeof(entity); i++) {
        printf("Entity: %s\n", entities[i].name);
        printf("Description: %s\n", entities[i].description);
        printf("Attributes:\n");
        for (int j = 0; j < entities[i].num_attributes; j++) {
            printf("    %s: %s (%s)\n", entities[i].attributes[j].name, entities[i].attributes[j].value, entities[i].attributes[j].type);
        }
        printf("\n");
    }

    return 0;
}