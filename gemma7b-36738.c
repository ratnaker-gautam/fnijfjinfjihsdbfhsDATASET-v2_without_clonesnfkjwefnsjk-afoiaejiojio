//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_LOCATIONS 10

typedef struct Item {
    char name[20];
    int quantity;
    struct Location *location;
} Item;

typedef struct Location {
    char location[20];
    int available_slots;
    struct Item **items;
} Location;

Item items[MAX_ITEMS];
Location locations[MAX_LOCATIONS];

void initializeItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].quantity = 0;
        items[i].location = NULL;
    }
}

void initializeLocations() {
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        locations[i].location[0] = '\0';
        locations[i].available_slots = 0;
        locations[i].items = NULL;
    }
}

void addItem(char *name, int quantity, char *location) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].location = &locations[0];

            for (int j = 0; j < MAX_LOCATIONS; j++) {
                if (locations[j].available_slots > 0) {
                    locations[j].items = realloc(locations[j].items, (locations[j].available_slots + 1) * sizeof(Item *));
                    locations[j].items[locations[j].available_slots++] = &items[i];
                    items[i].location = &locations[j];
                    return;
                }
            }

            printf("Error: No available slots in any location.\n");
            return;
        }
    }

    printf("Error: Maximum number of items reached.\n");
    return;
}

void removeItem(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            items[i].quantity = 0;
            items[i].location = NULL;

            if (items[i].location) {
                locations[items[i].location - locations].available_slots--;
            }

            return;
        }
    }

    printf("Error: Item not found.\n");
    return;
}

void updateQuantity(char *name, int newQuantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = newQuantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
    return;
}

int main() {
    initializeItems();
    initializeLocations();

    addItem("Apple", 10, "A1");
    addItem("Banana", 5, "A1");
    addItem("Orange", 7, "A2");

    updateQuantity("Apple", 15);

    removeItem("Banana");

    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s - %d - %s\n", items[i].name, items[i].quantity, items[i].location->location);
    }

    return 0;
}