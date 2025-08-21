//Falcon-180B DATASET v1.0 Category: Recursive ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 100
#define NUM_OBJECTS 5
#define NUM_ATTRIBUTES 3

typedef struct {
    char name[20];
    int value;
    int weight;
} object;

void generate_objects(object objects[NUM_OBJECTS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_OBJECTS; i++) {
        strcpy(objects[i].name, "Object ");
        int random_value = rand() % 100;
        objects[i].value = random_value;
        objects[i].weight = random_value * 10;
    }
}

int compare_objects(const void *a, const void *b) {
    const object *obj1 = a;
    const object *obj2 = b;
    if (obj1->value > obj2->value) {
        return 1;
    } else if (obj1->value < obj2->value) {
        return -1;
    } else {
        return 0;
    }
}

void print_objects(object objects[NUM_OBJECTS]) {
    for (int i = 0; i < NUM_OBJECTS; i++) {
        printf("%s: Value %d, Weight %d\n", objects[i].name, objects[i].value, objects[i].weight);
    }
}

int main() {
    object objects[NUM_OBJECTS];
    generate_objects(objects);
    qsort(objects, NUM_OBJECTS, sizeof(object), compare_objects);
    print_objects(objects);
    return 0;
}