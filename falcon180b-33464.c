//Falcon-180B DATASET v1.0 Category: Recursive ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
} item_t;

item_t items[MAX_ITEMS];

int num_items = 0;

void add_item(char* name, char* description) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items!\n");
        return;
    }

    strcpy(items[num_items].name, name);
    strcpy(items[num_items].description, description);

    num_items++;

    printf("Item added: %s\n", name);
}

void remove_item(int index) {
    if (index < 0 || index >= num_items) {
        printf("Error: Invalid item index!\n");
        return;
    }

    num_items--;

    printf("Item removed: %s\n", items[index].name);
}

void list_items() {
    if (num_items == 0) {
        printf("No items found.\n");
        return;
    }

    printf("Item list:\n");

    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - %s\n", i+1, items[i].name, items[i].description);
    }
}

int main() {
    srand(time(NULL));

    add_item("Scrap Metal", "A piece of metal salvaged from the ruins.");
    add_item("Bottled Water", "A bottle of clean water, a rare commodity.");
    add_item("Canned Food", "A can of preserved food, a staple in the wasteland.");

    list_items();

    remove_item(1);

    list_items();

    return 0;
}