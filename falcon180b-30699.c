//Falcon-180B DATASET v1.0 Category: Data mining ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DATA_SIZE 1000
#define MAX_DATA_SETS 100
#define MAX_DATA_ITEMS 10

typedef struct {
    int id;
    char name[50];
    double value;
} data_item_t;

typedef struct {
    int num_items;
    data_item_t items[MAX_DATA_ITEMS];
} data_set_t;

typedef struct {
    int num_sets;
    data_set_t sets[MAX_DATA_SETS];
} data_t;

void generate_random_data(data_t* data) {
    srand(time(NULL));

    for (int i = 0; i < data->num_sets; i++) {
        data_set_t* set = &data->sets[i];
        set->num_items = rand() % MAX_DATA_ITEMS + 1;

        for (int j = 0; j < set->num_items; j++) {
            data_item_t* item = &set->items[j];
            item->id = rand() % MAX_DATA_SIZE;
            strcpy(item->name, "Item ");
            sprintf(&item->name[6], "%d", item->id);
            item->value = rand() % 1000 / 10.0;
        }
    }
}

void print_data_set(data_set_t* set) {
    printf("Data Set %d:\n", set->num_items);

    for (int i = 0; i < set->num_items; i++) {
        data_item_t* item = &set->items[i];
        printf("ID: %d, Name: %s, Value: %.2f\n", item->id, item->name, item->value);
    }
}

void print_data(data_t* data) {
    for (int i = 0; i < data->num_sets; i++) {
        data_set_t* set = &data->sets[i];
        printf("Data Set %d:\n", i + 1);
        print_data_set(set);
    }
}

int main() {
    data_t data;
    data.num_sets = MAX_DATA_SETS;

    generate_random_data(&data);
    print_data(&data);

    return 0;
}