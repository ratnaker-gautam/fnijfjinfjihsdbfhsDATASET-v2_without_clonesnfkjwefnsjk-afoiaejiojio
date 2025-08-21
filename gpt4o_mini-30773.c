//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_ITEMS 3

typedef struct {
    char name[30];
    char description[100];
} Item;

typedef struct {
    char name[30];
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
} Planet;

void initialize_planets(Planet *planets) {
    // Initialize planet details
    strcpy(planets[0].name, "Zyphor");
    strcpy(planets[0].description, "A lush green planet filled with strange flora.");
    planets[0].item_count = 2;
    strcpy(planets[0].items[0].name, "Golden Leaf");
    strcpy(planets[0].items[0].description, "A leaf that glitters like gold.");
    strcpy(planets[0].items[1].name, "Zyphorian Fruit");
    strcpy(planets[0].items[1].description, "A round fruit that tastes like a mix of apple and banana.");

    strcpy(planets[1].name, "Xelton");
    strcpy(planets[1].description, "A desert planet with vast sandy dunes and hidden treasures.");
    planets[1].item_count = 1;
    strcpy(planets[1].items[0].name, "Glowing Crystal");
    strcpy(planets[1].items[0].description, "A crystal that shines brightly in the dark.");

    strcpy(planets[2].name, "Qarax");
    strcpy(planets[2].description, "A planet covered in ice and snow, inhabited by mysterious creatures.");
    planets[2].item_count = 1;
    strcpy(planets[2].items[0].name, "Ice Shard");
    strcpy(planets[2].items[0].description, "A sharp shard of ice that never melts.");

    strcpy(planets[3].name, "Vortexia");
    strcpy(planets[3].description, "A planet known for its strong gravitational storms.");
    planets[3].item_count = 0;

    strcpy(planets[4].name, "Elonia");
    strcpy(planets[4].description, "A vibrant planet with stunning landscapes and friendly natives.");
    planets[4].item_count = 2;
    strcpy(planets[4].items[0].name, "Elonian Pendant");
    strcpy(planets[4].items[0].description, "A beautiful pendant given as a token of friendship.");
    strcpy(planets[4].items[1].name, "Healing Herb");
    strcpy(planets[4].items[1].description, "An herb that has the power to heal.");
}

void print_planet_info(const Planet *planet) {
    printf("Planet: %s\n", planet->name);
    printf("Description: %s\n", planet->description);
    printf("Items found:\n");
    for (int i = 0; i < planet->item_count; i++) {
        printf(" - %s: %s\n", planet->items[i].name, planet->items[i].description);
    }
    printf("\n");
}

void explore_planets(const Planet *planets, int count) {
    printf("Welcome to the Space Adventure!\n");
    printf("Prepare to explore the following planets:\n");

    for (int i = 0; i < count; i++) {
        print_planet_info(&planets[i]);
    }

    printf("Which planet would you like to explore? (Enter 1-%d): ", count);
    int choice;
    scanf("%d", &choice);
    if (choice < 1 || choice > count) {
        printf("Invalid choice! Please choose a planet between 1 and %d.\n", count);
        return;
    }

    printf("You are exploring %s!\n", planets[choice - 1].name);
    if (planets[choice - 1].item_count > 0) {
        printf("You found some items here!\n");
        for (int i = 0; i < planets[choice - 1].item_count; i++) {
            printf(" - %s\n", planets[choice - 1].items[i].name);
        }
    } else {
        printf("No items were found here, but the scenery is breathtaking!\n");
    }
}

int main() {
    srand(time(NULL));
    Planet planets[MAX_PLANETS];
    initialize_planets(planets);
    explore_planets(planets, MAX_PLANETS);
    
    printf("Thank you for joining the Space Adventure! Come back soon!\n");
    return 0;
}