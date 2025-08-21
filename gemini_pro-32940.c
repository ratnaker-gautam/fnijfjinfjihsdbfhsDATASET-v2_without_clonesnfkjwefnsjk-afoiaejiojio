//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM_OBJECTS 1000
#define MAX_WEIGHT_CAPACITY 1000

typedef struct {
    int weight;
    int value;
} Object;

typedef struct {
    Object objects[MAX_NUM_OBJECTS];
    int num_objects;
} Knapsack;

void initialize_knapsack(Knapsack *knapsack) {
    knapsack->num_objects = 0;
}

void add_object_to_knapsack(Knapsack *knapsack, Object object) {
    knapsack->objects[knapsack->num_objects++] = object;
}

int compare_objects_by_value_per_weight(const void *a, const void *b) {
    const Object *object1 = (const Object *)a;
    const Object *object2 = (const Object *)b;

    return (object1->value / object1->weight) - (object2->value / object2->weight);
}

void sort_objects_by_value_per_weight(Knapsack *knapsack) {
    qsort(knapsack->objects, knapsack->num_objects, sizeof(Object), compare_objects_by_value_per_weight);
}

int fill_knapsack_greedily(Knapsack *knapsack, int weight_capacity) {
    int total_value = 0;
    int current_weight = 0;

    for (int i = 0; i < knapsack->num_objects; i++) {
        Object object = knapsack->objects[i];

        if (current_weight + object.weight <= weight_capacity) {
            total_value += object.value;
            current_weight += object.weight;
        } else {
            break;
        }
    }

    return total_value;
}

int main() {
    Knapsack knapsack;

    initialize_knapsack(&knapsack);
    add_object_to_knapsack(&knapsack, (Object){10, 50});
    add_object_to_knapsack(&knapsack, (Object){20, 60});
    add_object_to_knapsack(&knapsack, (Object){30, 70});
    add_object_to_knapsack(&knapsack, (Object){40, 80});

    sort_objects_by_value_per_weight(&knapsack);

    int weight_capacity = 50;

    int total_value = fill_knapsack_greedily(&knapsack, weight_capacity);

    printf("The total value of the objects in the knapsack is: %d\n", total_value);

    return 0;
}