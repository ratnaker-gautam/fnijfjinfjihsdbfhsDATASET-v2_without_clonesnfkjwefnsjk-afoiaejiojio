//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 5
#define GALAXY_SIZE 10
#define MAX_ENCOUNTERS 3

typedef struct {
    char name[30];
    int size;
} Item;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    Item items[MAX_ITEMS];
    int item_count;
} Spaceship;

void initialize_spaceship(Spaceship *ship) {
    ship->pos.x = 0;
    ship->pos.y = 0;
    ship->item_count = 0;
}

void generate_item(Item *item) {
    const char *item_names[] = {"Space Fuel", "Energy Shield", "Laser Cannon", "Nano Repair Kit", "Galactic Map"};
    int random_index = rand() % 5;
    snprintf(item->name, sizeof(item->name), "%s", item_names[random_index]);
    item->size = rand() % 10 + 1;  // Random size between 1 and 10
}

void collect_item(Spaceship *ship) {
    if (ship->item_count < MAX_ITEMS) {
        Item new_item;
        generate_item(&new_item);
        ship->items[ship->item_count++] = new_item;
        printf("Collected: %s (Size: %d)\n", new_item.name, new_item.size);
    } else {
        printf("No more space to collect items!\n");
    }
}

void move_spaceship(Spaceship *ship) {
    ship->pos.x = (ship->pos.x + (rand() % 3 - 1) + GALAXY_SIZE) % GALAXY_SIZE; // Random move (-1, 0, 1 in x)
    ship->pos.y = (ship->pos.y + (rand() % 3 - 1) + GALAXY_SIZE) % GALAXY_SIZE; // Random move (-1, 0, 1 in y)
    printf("Spaceship moved to position (%d, %d)\n", ship->pos.x, ship->pos.y);
}

void encounter_event(Spaceship *ship) {
    int event_type = rand() % 3;
    
    if (event_type == 0) {
        printf("Encountered a friendly alien trader!\n");
        collect_item(ship);
    } else if (event_type == 1) {
        printf("Oh no! Space debris has damaged the ship!\n");
        if (ship->item_count > 0) {
            printf("Using a Nano Repair Kit to fix the damage.\n");
            ship->item_count--;  // Assuming a repair kit is used
        } else {
            printf("But there are no repair kits! The ship is stranded!\n");
            exit(0);
        }
    } else {
        printf("Found an asteroid field! Dodge or risk collision!\n");
        if (rand() % 2 == 0) {
            printf("Successfully dodged the asteroids!\n");
        } else {
            printf("Collision! The spaceship takes damage!\n");
            exit(0);
        }
    }
}

int main() {
    srand(time(NULL));

    Spaceship ship;
    initialize_spaceship(&ship);
    
    printf("Welcome to the Galactic Adventure Game!\n");
    printf("Navigate your spaceship through the galaxy and survive unexpected encounters!\n");

    for (int turns = 0; turns < MAX_ENCOUNTERS; turns++) {
        printf("\n--- Turn %d ---\n", turns + 1);
        
        move_spaceship(&ship);
        encounter_event(&ship);
        
        printf("Current items on board:\n");
        for (int i = 0; i < ship.item_count; i++) {
            printf("- %s (Size: %d)\n", ship.items[i].name, ship.items[i].size);
        }
    }

    printf("\nThe adventure ends here; you have navigated the galaxy!\n");
    return 0;
}