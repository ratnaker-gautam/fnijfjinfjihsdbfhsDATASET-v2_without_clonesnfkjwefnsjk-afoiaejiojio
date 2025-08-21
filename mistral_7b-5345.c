//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int id;
    float price;
} Item;

#define MAX_ITEMS 10

Item database[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int id, float price) {
    if (num_items < MAX_ITEMS) {
        strcpy(database[num_items].name, name);
        database[num_items].id = id;
        database[num_items].price = price;
        num_items++;
        printf("Item added successfully.\n");
    } else {
        printf("Database is full. Cannot add item.\n");
    }
}

void remove_item(int id) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (database[i].id == id) {
            for (int j = i; j < num_items - 1; j++) {
                database[j] = database[j + 1];
            }
            num_items--;
            printf("Item removed successfully.\n");
            break;
        }
    }

    if (i == num_items) {
        printf("Item not found in database.\n");
    }
}

void search_item(int id) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (database[i].id == id) {
            printf("Name: %s, ID: %d, Price: %.2f\n", database[i].name, database[i].id, database[i].price);
            return;
        }
    }

    printf("Item not found in database.\n");
}

int main() {
    add_item("Sword of Fire", 1, 50.0);
    add_item("Bow of Ice", 2, 75.0);
    add_item("Shield of Thunder", 3, 100.0);

    search_item(1);

    remove_item(2);

    search_item(2);

    return 0;
}