//Falcon-180B DATASET v1.0 Category: Data mining ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ATTRIBUTES 10
#define MAX_VALUE_LENGTH 50

typedef struct {
    char name[MAX_VALUE_LENGTH];
    int value;
} Attribute;

typedef struct {
    Attribute attributes[MAX_ATTRIBUTES];
    int num_attributes;
    int *values;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} DataSet;

void initialize_dataset(DataSet *dataset) {
    dataset->num_items = 0;
}

void add_item(DataSet *dataset, Item *item) {
    dataset->items[dataset->num_items++] = *item;
}

void print_item(Item *item) {
    printf("Item: ");
    for (int i = 0; i < item->num_attributes; i++) {
        printf("%s: %d ", item->attributes[i].name, item->values[i]);
    }
    printf("\n");
}

void print_dataset(DataSet *dataset) {
    for (int i = 0; i < dataset->num_items; i++) {
        print_item(&dataset->items[i]);
    }
}

void mine_data(DataSet *dataset, int target_attribute, int target_value) {
    for (int i = 0; i < dataset->num_items; i++) {
        if (dataset->items[i].values[target_attribute] == target_value) {
            print_item(&dataset->items[i]);
        }
    }
}

int main() {
    DataSet dataset;
    initialize_dataset(&dataset);

    Item item1;
    strcpy(item1.attributes[0].name, "Color");
    item1.attributes[0].value = 0;
    item1.values[0] = 1; // Red
    add_item(&dataset, &item1);

    Item item2;
    strcpy(item2.attributes[0].name, "Color");
    item2.attributes[0].value = 0;
    item2.values[0] = 2; // Blue
    add_item(&dataset, &item2);

    Item item3;
    strcpy(item3.attributes[0].name, "Size");
    item3.attributes[0].value = 1;
    item3.values[0] = 1; // Small
    add_item(&dataset, &item3);

    print_dataset(&dataset);

    mine_data(&dataset, 0, 1);

    return 0;
}